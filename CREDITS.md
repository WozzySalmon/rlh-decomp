# Credits & Resources

This decompilation of *Run Like Hell* (PS2, USA `SLUS-20037`) stands on the work
of many open-source tools, compiler archives, researchers, and communities.
Thank you to everyone who built, documented, and shared these resources.

<!--
  Adding a new entry:
  Pick the closest section below and add a bullet in this format:
  - **[Name](URL)** (Author/Maintainer, License if relevant) — What we used it for.
-->

## Companion Project

- **[RLH-Rust-Bevy](https://github.com/WozzySalmon/RLH-Rust-Bevy)** (WozzySalmon) — Companion native Rust/Bevy port of *Run Like Hell*. Provided the initial Ghidra symbol export and function notes (`local-reference/ghidra-symbols.json`, `docs/research/function-notes.tsv`) and the fast Rust R5900 interpreter (`scripts/r5900/`) used by `scripts/swap_check.py` and `scripts/coverage_map.py`.

## Build & Decompilation Toolchain

- **[decomp.me compiler archive](https://github.com/decompme/compilers)** (decomp.me maintainers) — Preserved PS2 Emotion Engine compiler packs, including SN Systems' `2.9-ee-991111b/r4` (`ee-gcc2.9-991111.tar.gz`), Sony's `2.9-ee-991111` (`ee-gcc2.9-991111.tar.xz`), SN Systems' `ps2eeas` 1.8.19.316 (from `ee-gcc2.95.2-273a.tar.gz`), and `ee-gcc2.96`.
- **[wibo](https://github.com/decompals/wibo)** (decompals) — Lightweight Windows executable runner on Linux, running SN Systems' `cc1.exe`, `cc1plus.exe`, and `ps2eeas.exe` roughly 8× faster than Wine with identical output.
- **[Wine](https://www.winehq.org/)** (WineHQ contributors) — Fallback Windows compatibility layer for running SN Systems' compiler and assembler on Linux.
- **[GNU Binutils](https://www.gnu.org/software/binutils/)** (Free Software Foundation & contributors) — MIPS R5900-capable `mips-linux-gnu-ld` and `mips-linux-gnu-objdump` used for linking swap-check objects, disassembly, and verification.
- **[ps2dev / ps2sdk](https://github.com/ps2dev/ps2dev)** (ps2dev contributors) — Open-source PlayStation 2 homebrew toolchain used to build the real-hardware FPU/VU0 verification test ([`scripts/hwtest/`](scripts/hwtest/README.md)).

## Reverse Engineering, Matching & Testing

- **[Ghidra](https://github.com/NationalSecurityAgency/ghidra)** (NSA & contributors) — Initial binary analysis, disassembly, and function discovery across `SLUS_200.37`.
- **[decomp-permuter](https://github.com/simonlindholm/decomp-permuter)** (simonlindholm & contributors) — Automated AST-level permutation search for resolving register allocation and instruction-scheduling differences ([`scripts/permuter/`](scripts/permuter/README.md)), built on **[pycparser](https://github.com/eliben/pycparser)** (Eli Bendersky).
- **[PCSX2](https://github.com/PCSX2/pcsx2)** (PCSX2 Team & contributors) — Savestate and playthrough trace capture, headless input-recording replay ([`scripts/replay_p2m2/`](scripts/replay_p2m2/)), and power-on boot verification of the rebuilt `SLUS_200.37` ([`scripts/run_game.py`](scripts/run_game.py)).
- **[Python](https://www.python.org/) & [NumPy](https://numpy.org/)** (Python Software Foundation & NumPy contributors) — Build orchestration, in-process object verification (`scripts/match_check.py`, `scripts/build_game.py`), progress heatmap generation (`scripts/progress_map.py`), and RAM diffing (`scripts/swap_check.py`).
- **[Rust](https://www.rust-lang.org/)** (Rust Foundation & contributors) — Powers the companion R5900 interpreter used for behavioral replay verification.

## Compiler & Library Reference Sources

- **[GNU Compiler Collection (GCC 2.9 / 2.95)](https://gcc.gnu.org/)** (Free Software Foundation & GCC contributors) — Upstream base of EE GCC `2.9-ee-991111`, referenced to understand RTL dumps, global register allocation, GCSE, and Haifa instruction scheduling (`-fsched-verbose-9`).
- **RenderWare 3.2** (Criterion Software) — Public RenderWare API, types, and macro conventions used to identify engine/library calls and custom PS2 packet helpers (the RenderWare libraries themselves stay original bytes from the disc).
- **[libpng](http://www.libpng.org/pub/png/libpng.html) & [zlib](https://zlib.net/)** (libpng contributors; Jean-loup Gailly & Mark Adler) — Public headers used to identify linked library calls in `SLUS_200.37` (kept as original bytes from the disc).

## People & Communities

Thank you to the broader PlayStation 2 reverse-engineering and decompilation
communities for preserving old toolchains, documenting R5900/VU0 behavior, and
sharing matching knowledge:

- **The PS2 Decomp & ps2dev communities** — For maintaining compiler archives, PS2 hardware documentation, and shared decompilation tools.

## Original Game & Middleware

- **Digital Mayhem** — Original developers of *Run Like Hell* (2002).
- **Interplay Entertainment** (and current rights holders) — Original publishers and IP owners.
- **Criterion Software** — Original developers of RenderWare.

This project is an independent, non-commercial effort for preservation and
educational purposes. No copyrighted game assets or binaries are included; you
must provide your own legally obtained copy of the game.
