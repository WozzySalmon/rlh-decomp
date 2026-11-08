# The float test on a real PS2

Checks the R5900 interpreter's float rules against the console itself.
`swap_check.py` trusts those rules wherever the decompiled C does its
floating-point arithmetic in a different order from the original's;
PCSX2 doesn't reproduce the PS2's float arithmetic exactly, so only the
hardware can say whether they are right.

`kernel.c` runs the FPU and VU0 operations the game uses (counted from
`SLUS_200.37`'s disassembly, 2026-11-08: `add.s sub.s mul.s div.s sqrt.s
abs.s neg.s cvt.w.s cvt.s.w c.lt.s c.le.s c.eq.s`, no FPU accumulator
ops; on VU0 the add/sub/mul, the transform pattern (`vmulax`, `vmadday`,
`vmaddz`), the length and normalize patterns of `maths.h` and
`camera_actor.h`, `vdiv vrsqrt vsqrt vitof0 vftoi0`, and `vrinit` /
`vrnext`) on edge-case and random operands, about 110,000 cases. The
same compiled kernel runs on the PS2 (`main.c`, which saves the results
to the memory card) and in the interpreter (`compare.py`), instruction
for instruction.

State (2026-11-08): the kernel runs in the interpreter (verified); it has
not run on the PS2 yet (open).

## Build

Needs the ps2dev toolchain (v2.0.0, `ps2dev-ubuntu-latest.tar.gz` from
github.com/ps2dev/ps2dev releases), unpacked so that `PS2DEV` is
`/root/tools/ps2dev/ps2dev` (or pass `PS2DEV=...`). Not committed.

    make            # rlhfpu.elf

## Run on the PS2 (a console with Free McBoot)

1. Copy `rlhfpu.elf` to a USB stick (FAT32, MBR; a small, old stick is
   the safest on the fat PS2's USB 1.1).
2. Boot into FMCB, open uLaunchELF, go to `mass:/` and launch
   `rlhfpu.elf`.
3. It runs in a second or two, shows a checksum per section and saves
   `mc0:/RLHFPU/RESULTS.BIN` (about 430 KB; `mc1:` if `mc0:` fails).
4. Reset, open uLaunchELF's FileBrowser, copy `mc0:/RLHFPU/RESULTS.BIN`
   to `mass:/`.

## Compare

    python3 compare.py RESULTS.BIN

Each section's matching case count, and for the ones that differ the
operands, the interpreter's result and the PS2's. Without a file it
prints the interpreter's checksums, the same ones the PS2 shows on
screen, so a run can be checked from the TV alone (all 24 the same means
the rules hold for every case; a differing section needs the file).
