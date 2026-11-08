# Matching trial, agent C

| function | bytes | result | minutes | check runs | notes |
|---|---|---|---|---|---|
| sndcmd_set_bank_spu_address | 56 | MATCH (13 of 13 in place; check.sh reports LENGTH DIFFERS, target has a trailing alignment nop) | 1 | 1 | `static unsigned int` word (gp), then begin(14), arg_u32(address), send() as a tail call. First try. |
| pool_build_free_list | 88 | MATCH (21 of 21 in place; same trailing-nop length note) | 1 | 1 | Plain for loop over `pool->count` with a local `slot` pointer; struct fields re-read each iteration. First try. |
| entry | 176 | NOT-C | 1 | 0 | crt0: `sq` bss clear, two `syscall`s, `ei`, tail jump to libc_exit_to_kernel. |
| overlay_instance_node_create | 208 | MATCH (51 instructions) | 3 | 2 | Only fix: the two stores into the new pipeline come in source order (offset 44 = 278 first, then 48 = 1). Everything else was first-try straightforward calls. |
| cutscene_draw_subtitle | 304 | MATCH (75 instructions), with one hack | 9 | 7 | See lessons. The first read of cutscene_audio_index is a lui/lw (not gp) while later reads are gp: reproduced with two names for the same word (an extern and a static); not natural source. |

## Lessons
- Length DIFFERS by exactly one instruction with 0 in-place diffs: the target includes the trailing alignment nop (size is a multiple of 8). Not a source problem; count it as a match.
- `AT(0x...)` header externs live in `.data` via a section attribute, so GCC emits explicit `lui %hi`/`%lo` with a real register. Plain `extern int x;` in the candidate emits the macro `lw $r,x` / `sb $0,x`, which the assembler expands to `lui at` for stores and `lui r` for loads. The target uses the macro form for externals (`lui at,0x41; sb zero,1040(at)`), so declare externals plainly in the candidate instead of including the AT headers. (The macro form in a delay slot trips the "macro after nomacro" build error: that tells you the variable should be a gp-relative static instead.)
- A `static` word defined in the file is gp-relative; a plain extern is not. A variable that the target reads both ways cannot be one C declaration; two names were needed here.
- Re-reading a global array element after a call (`cutscene_subtitles[idx]` three times) is how the original repeats loads; holding it in a local `line` removed those reloads and changed the register use. Write the expression out each time.
- Local array with an initialiser (`unsigned char c[4] = {...}`) becomes a copy (lwl/lwr/swl/swr) from a .sdata literal; its position in the output follows the declaration: put it in a block after the earlier call to move the copy after that call.
- `if (n >= 43) A; else B;` compiled to `sltiu; bne -> B` with A as the fall-through; `if (n < 43) B; else A;` produced the inverted branch. The branch polarity follows which arm is written first.
- Struct stand-ins with fields for pure stores: store order in source is the emitted order for independent stores.
