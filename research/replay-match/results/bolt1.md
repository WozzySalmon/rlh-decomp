# The bolt pipeline's packet words: a behaviour fix (tree bolt1)

Both files DIFFERed alone in the recheck for one reason: the bolt draw leaves its `$t3` in the packet the draw
builds, and the scratchpad words the recheck compares (`0x700000e8` and `0x700001a8`, one per packet instance) hold
that register. In the original it is the bolt end array's pointer walked past the last bolt; in ours it was a
`lui` page, `0x00410000`.

| file | before | after | swap_check | match_check |
|---|---|---|---|---|
| src/bolt_instance_setup.c | DIFFERS alone (`0x00410000` for `0x00aff4c0`) | SAME | `--reaching`: SAME on every state that reaches it | NO MATCH 106 (ours 90 words, original 106) |
| src/bolt_node_write_draw_params.c | DIFFERS alone (`0x00410000` for `0x00aff4c0`) | SAME | `--reaching`: SAME on all 35 reaching states | NO MATCH 84 (ours 69 words, original 84) |

## bolt_instance_setup

The original's loop walks the end array in `$t3` (`addiu t3,t3,16` once per bolt) and returns with
`$t3 = buffers->end + object->count * 16`; the packet gets that value. Our C kept `node->object` in `$t3`, so the
packet got something else. The register was proved: the same walked-end-pointer C pinned to `$t0`
(`build/pass2/bolt1/var/s_t0.c`) still DIFFERS, and pinned to `$t3` is SAME. What the game copies and how is open:
the word sits next to `0x0016ffd4` (an address inside frontend_draw) in a 16-byte block, so it is the draw's
descriptor, not one of this function's own stores.

The fix (in the file): load the five arrays into locals so they stop being re-read through `buffers`, and walk the
end pointer (`(*end)[0..3] = ...; end++;`), pinned to `$t3` with a commented nudge. That is also the original's
loop shape: it holds the end pointer in `$t3` and advances it.

`python3 scripts/swap_check.py --reaching src/bolt_instance_setup.c`: SAME (the last state stops on the step limit
on both machines). The three named failing states, u0216367 at 61, u0231615 and u0233878, are included.

Not matched: 106 words, ours 90 against 106. The original keeps three pointers per 16-byte array (a base advanced
by 16, a `+4` derived from it, and a `+12` advanced by 16), `object` in s0, the pool's page in s1 and the counter in
t9; ours has one walked pointer per array. Shapes tried and rejected (scratch builds under `build/pass2/bolt1/var/`):
one pointer per array with a `[4]` type, a struct row, a union row, flat `float[i*4+k]`, separate int/float
pointers per field, three walked pointers per array, a base plus a `w` pointer, the target's literal addressing
(`-12(p12)`, `0(p4)`, `4(p4)`, `0(p12)`), and all 24 statement orders. GCC 2.9 merged each array into one biv
(90-100 words) or derived `+4`/`+12` once at entry. The split survives when the `+4` pointer is a real walked
pointer (`build/pass2/bolt1/var/h.c`, 97 words) but the original *derives* its `+4` from the base
(`addiu t6,t4,4` after `t4 += 16`), which no shape reached. Pinning `object` to s0 and the counter to t9 raises the
similarity to 49.5% (100 words), but the counter pin blocks the core/edge strength reduction. Next pass: start from
`h.c` and find what makes recombine_givs eliminate the `+4` pointer instead of the base.

## bolt_node_write_draw_params

The original never writes `$t3`: it reloads `dma_cursor` (`0x410e94`) for every push and stores it back, so the
draw's leftover `$t3` (the end-array pointer) reaches the packet. Our C advanced `dma_cursor` after each push and
GCC kept the address of the global in `$t3` (`lui t3` + `lw/sw 0(t3)`), so the packet got `0x00410000`, that `lui`
page.

The fix (in the file): keep the packet cursor in a local (`unsigned long long *cursor = dma_cursor;` ... and
`dma_cursor = cursor;` at the end). The cursor's address now lands in t2 and the draw word's in t0; `$t3` is never
named, so the caller's value reaches the packet. `swap_check.py --reaching` says SAME on all 35 reaching states
(log: `build/pass2/bolt1/reaching_params.log`), including the three states the task named.

Not matched: 84 words, ours 69 against 84. The earlier attempt (`research/replay-match/results/r122.md`) reached 64
words with the MAKE128/`pcpyld` closing word, the pinned tag and a barrier after the first push; it was blocked by
the three 8-byte-align nops and the second half's registers. A matching C must also keep `&dma_cursor` out of a
register that the draw leaks: the original rebuilds the global's address each time and stores it back after every
push.

## Gate

- `python3 research/matching-run/gate.py self src/bolt_instance_setup.c src/bolt_node_write_draw_params.c`:
  `self check: OK`.
- Both files carry a hand-written UNCHECKED verdict with their current count, in the shape `verdict.py` parses;
  `verdict.py --check` finds no disagreement. (`verdict.py` cannot write a first verdict for a NO MATCH, so it was
  written by hand.)
- `gate.py check` maps `src/bolt_instance_setup.c` to batch r148, which has no `results/r148.md`; a plain
  `gate.py check` or `collect` would flag it and `restore-unfinished` would put it back. That row or `--lead` is
  needed. `bolt_node_write_draw_params.c` is batch r122, whose results file exists.
- The `.orig` copies are `build/pass2/bolt1/bolt_instance_setup.c.orig` and
  `build/pass2/bolt1/bolt_node_write_draw_params.c.orig`.

## Header changes for the lead

none.

## Lessons

- The bolt packet's scratchpad words `0x700000e8`/`0x700001a8` are the draw's `$t3`. A function in the draw path
  that leaves a different `$t3` changes the packet even when every store it makes is right. Both broken files leaked
  it: one held the object, the other a global's address page.
- When a packet word differs but the function's own stores are right, look at the caller-saved registers the
  function leaves behind, not only at its memory writes. The same C with the same walk pinned to `$t0` still
  differs; only `$t3` fixes it.
- Pin a value only after the plain shape is right: pinning the counter to `$t9` (the original's register) blocked
  the core/edge strength reduction and left the loop re-indexing.
