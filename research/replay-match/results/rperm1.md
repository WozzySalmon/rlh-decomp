# Matching the replay-checked, batch rperm1 (the permuter's tries, carried into src/)

All 7 functions now MATCH by `scripts/match_check.py`. `python3 research/matching-run/gate.py self` on the 7 files
says `self check: OK`. No header was changed. Runs are match_check runs: one for the before count on the file as it
was, one to confirm the change, one in `verdict.py`, one in `gate.py self`.

| function | before | after | runs | what made it match, or how close and what is left |
|---|---|---|---|---|
| creature_pick_idle_fidget | NO MATCH 11 (ours 29 words, original 28) | MATCH | 4 | The picked clip goes through a local whose address is taken and is read back from it, `clip = record ? record->clip : 0; return *(&clip);`. The original branches likely on the null test at +0x50 and loads the clip straight into v0 at +0x58; written as a direct `return record ? ... : 0` GCC keeps it in v1 and copies it to v0, which is the extra word (29 against 28) and one branch target off. The try's `cinematic_mode_get() != 0` temporary was not needed. |
| curve_scalar | NO MATCH 15 | MATCH | 4 | `mid` declared (and zeroed) before `lo`, which fixes the four initialisation words' registers; and the interpolated key's second word read first, off an address-taken keys pointer (`kp = &keys; key_value = (*kp)[mid * 2 + 1]; k0 = *kp + mid * 2;`), reused in the final expression. That gives the original's two keys registers (the load used after the loop, a copy in it) and its addu with the scaled index first at +0x68. |
| curve_range | NO MATCH 25 | MATCH | 4 | The loop reads the keys through the address-taken pointer (`kp = &keys; d = t - (*kp)[mid * 3];`), and the y share is computed before the z share, through a local, `range = ...; v[0] = z; v[1] = range;`. Together they give the original's registers in the setup at +0x00..0x1c, its interleaved y and z arithmetic at +0x8c..+0xb8, and its stores at +0xbc (v[0]) and +0xc0 (v[1]). The VU0 block is unchanged. |
| matrix_rotation_y | NO MATCH 15 | MATCH | 4 | cos read before sin, and the stores written in the original's order with pos.w's 1.0 last. No nudge is needed: the try's `long` return type and its `s = 1.0f; f[15] = s` are the permuter's noise, and `void` matches (`include/maths.h` stays as it is). |
| creature_follow_path_target | NO MATCH 4 | MATCH | 5 | The move-target arm's load/store pairs: a one-pass do-while holds the x store and the y load together, and the z pair is one assignment, `f = point.z = mt->z;`. A plain statement order lets GCC hoist the y load above the x store. Run 5 because the first `verdict.py --adopt` found the file's old UNCHECKED line and adopted nothing. |
| curve_vector | NO MATCH 9 | MATCH | 4 | The lookup through the address-taken pointer, `mid` before `lo`, and the key's base as the sum of two integers, `k0 = (float *)(mid * 16 + (int)keys);`. The last is the only form found that puts the scaled index first in the original's addu at +0x68; every spelling with the pointer on the left (`keys + mid * 4`, `&keys[mid * 4]`, `(char *)keys + mid * 16`) folds back to base-first, which was the 1 word the permuter stopped at. |
| stick_axis_value | NO MATCH 13 (ours 47 words, original 49) | MATCH | 4 | The product and the dead-zone subtraction as two statements (the original keeps the product in v's own register, mul.s f1,f0,f1 at +0x70 then sub.s f1,f1,f2), and the sign as an if with a return in each arm, the positive one first: `if (raw >= 0) return v; return -v;`. The ternary is if-converted (bgez, div.s, neg.s at +0x98..+0xa0); the original branches to the negative arm and jumps over it. The try's `(unsigned char) 0.65f` divides by zero and its identical if/else arms do nothing, so neither was carried over. |

Nothing here is a behaviour change. The seams are statement order, one alias per file, a declared-but-inline
temporary, and one integer sum of an address in curve_vector, which is the same address for every `mid` the function
can produce (the key size is 16 bytes). No constant and no string differs from the original's: every word and every
address matches, so this batch found none to report.

## Header changes for the lead

none

## Far off

none

## Lessons

- **The last word of a near match can be an `addu` with its operands the other way round.** The order is not the
  source's: a byte offset made by a shift, which is every power-of-two stride, comes out base first, and one made by
  `mult` comes out index first. The same holds for an address the addressing code builds for a memory subscript,
  which is index first. To get index first for a shift stride, write the sum as two integers
  (`(float *)(mid * 16 + (int)keys)`); `keys + mid * 4`, `&keys[mid * 4]`, `mid * 4 + keys`, an `unsigned` index and
  `(char *)keys + mid * 16` all fold back to base first (checked in isolation with cc1 and in the function).
- **An address-taken pointer local is what splits a loaded struct pointer into two registers**, the load used in
  part of the function and a copy in another, which is how all three curve functions' originals have it
  (`float **kp; kp = &keys;`). With a plain local GCC keeps one register and the whole register map shifts.
- **A value read through a subscript before the pointer's own arithmetic** makes GCC build the base address with the
  addressing code, index first, and the later pointer expression then CSEs to it. That is the cheap way to get the
  index-first addu without casting: read the word the expression would read anyway first, into a local, and reuse it.
- **The declaration order of zeroed locals is their emission order.** `int mid = 0; int lo = 0;` gives `mid`'s
  `daddu a0,zero,zero` before the load the other initialisers follow; `int lo = 0, mid = 0;` swaps them and with them
  a0..a3 for the rest of the function (worth 6 words in curve_scalar).
- **A ternary that ends a function is if-converted; an if with a `return` in each arm is not.** `raw < 0 ? -v : v`
  becomes `bgez` plus `div.s` and `neg.s`; `if (raw >= 0) return v; return -v;` gives the original's two arms with
  the negative one out of line after the jump. The divide is put in the branch's delay slot in both forms.
- **Divide the tries into behaviour and shape before carrying them over.** `long` return types,
  `(unsigned char) 0.65f`, `if (raw) { A } else { A }` and `new_var3 = 0.0f` inside a loop were among the permuter's
  changes that did nothing here; the ones that mattered were few, and each was checkable in the free loop without a
  match_check run.
