# Matching decomp of SLUS-20037: feasibility findings

2026-11-05. A one-session experiment: find the original compiler and flags, then try to byte-match a sample of real functions. Labels: **verified** (shown by a compile-and-compare here), **inferred** (reasoned from evidence, not proven), **open** (not answered).

## Short answer

- **The toolchain is found (verified).** Sony's EE GCC **2.9-ee-991111** compiler and the **2.9-ee-991111 assembler**, compiler at `-O2 -G8` and assembler at `-G0`. With that setup, 7 of the 8 sample functions match the PS2 code exactly, instruction for instruction (relocated address fields masked). The 8th got to 89% before I stopped.
- **The same compiler builds the RenderWare code (verified on 2 functions).** The libraries are not a separate toolchain problem.
- **The game is mostly C written in `.cpp` files (inferred).** Only 4 game classes have RTTI (`Graphics2D`, `CameraGraphics2D`, `CMemCard`, `CRLHMemCard`), and game code has only 124 indirect calls. The hard parts of C++ (vtables, templates, inheritance) are rare, which makes matching much easier than a typical C++ game.
- **A full match is still big (inferred).** About 3,900–4,500 functions and 1.6 MB of code. The functions sampled here were small. The time goes into the ~550 functions over 1 KB, the struct layouts, and the last few percent of register-allocation fiddling.

## The toolchain

Compilers came from decomp.me's public compiler archive (`github.com/decompme/compilers`, release `compilers`). They're unpacked under `../RLH work/decomp-feasibility/compilers/`.

| Build | Tail calls | `x*30` | Verdict |
|---|---|---|---|
| ee-gcc 2.9-991111 / 2.9-991111-01 | yes (`j`) | `mult` | **matches** (both builds identical on every sample) |
| ee-gcc 2.95.2-273a, 2.95.3-114, 2.95.3-136 | no | `mult` | ruled out: the game uses tail calls |
| ee-gcc 2.96-ee-001003-1 | yes | shifts | ruled out: the game multiplies by 30 with `mult` |

Fingerprints in the game code (verified): tail calls that restore `ra` then `j`; the EE's three-operand `mult` for small constants; global stores as `lui at` + `sw` (assembler macros, not split by the compiler); gp-relative access only for some globals; branch-likely instructions (2,755 in game code); functions aligned to 8 bytes.

How the flags were pinned down (verified):

1. **`-O2`.** `-O1` and `-O3`/`-Os` are worse or no different. Of the dozen `-f` switches tried on the 86-instruction function, only `-fno-schedule-insns2` changed anything, and it made the match worse.
2. **Compiler `-G8`, assembler `-G0`.** The compiler emits macro loads and stores. Run with `-G0`, the assembler expands them to absolute `lui`/`at` pairs for globals declared elsewhere, and keeps gp-relative access for the file's own small statics. That is the mix the game shows.
3. **The assembler has to be the 2.9-ee-991111 one.** The 2.10 assembler shipped with 2.96 leaves out the coprocessor-hazard `nop`s the game has after `mtc1` and `c.lt.s`.
4. **The C++ ABI is old g++ 2.x (verified).** The vptr sits at the end of the object, and vtable entries are 8 bytes (a 16-bit `this` adjustment plus the function pointer). A test class compiled with cc1plus produces the game's exact call sequence (`lw` vptr, `lh` delta, `lw` pfn, `jalr`, `addu this`).

Not settled (open): whether every file used the same flags; whether Sony's prebuilt libraries (libcdvd, libpad, libgraph...) came from this compiler; whether exceptions were on (`.gcc_except_table` is only 0x5c bytes); the link order and linker script.

## The sample

8 functions: 6 game and 2 RenderWare, picked to cover branches, a switch, a struct-array loop, float maths and a callback loop. "Match" means every instruction is identical once relocated address bits are masked (the linker fills those in).

| Function | Instr. | Result | What it took |
|---|---:|---|---|
| `intro_skip` | 10 | **100%** | Matched once the pad state was declared as an array or struct (a plain scalar gives a different register) |
| `gamestate4a_cb1` | 86 | 89% | Needed the switch's empty cases 0–2 written out so a jump table is used. Stopped with register choice and two duplicated case blocks left |
| `creature_is_down` | 15 | **100%** | First try |
| `npc_type_clip_entry` | 19 | **100%** | Second try (branch inverted) |
| `vec3_angle_between` | 36 | **100%** | Matched once the 991111 assembler was used |
| `shield_flash_timers_update` | 40 | **100%** | 7 tries; the shield array had to sit inside a larger global struct |
| `RwBBoxInitialize` | 14 | **100%** | First try |
| `RwFrameForAllObjects` | 30 | **100%** | Second try (loop shape) |

All of this, toolchain search included, took about 20 minutes of agent time. The reconstructed sources stay in `../RLH work/decomp-feasibility/work/`, not in the repo.

What the misses teach (verified): register allocation and branch layout depend on how the source is written (declaration order, `while` vs `for`, early return vs `break`, scalar vs array vs struct member). A match also tells you facts about the original source: the switch had cases 0–2, the shield array is a member of a larger struct. That is the "types and layouts" work the port wants anyway.

## How big a full match would be

From `docs/research/function-notes.tsv` (3,938 functions; Ghidra counts 4,546, and the missing ones make the sizes below a bit coarse):

| Part | Functions | Bytes | ≤64 B | ≤256 B | ≤1 KB | ≤4 KB | >4 KB |
|---|---:|---:|---:|---:|---:|---:|---:|
| gameplay | 1,522 | 772 K | 358 | 551 | 427 | 168 | 18 |
| engine (game-side render/load/sound) | 546 | 192 K | 166 | 244 | 104 | 25 | 7 |
| library (RenderWare, Sony, libc, libpng, zlib) | 1,870 | 724 K | 424 | 710 | 571 | 157 | 8 |

Game code is `0x100008`–`0x1eb747` (964 KB). Libraries follow up to `0x29c1ab` (724 KB). There's also 90 KB of hand-written VU microcode (`.vutext` plus the DVP overlays), which stays as assembly.

Rough effort (inferred: 8 small samples, one stopped short):

- **Functions up to 256 B (~2,450):** minutes each with an agent, going by this sample.
- **256 B–1 KB (~1,100):** untested; probably tens of minutes to a few hours each.
- **Over 1 KB (~380):** where most of the time goes: hours to days each. Some may never fully match without human tuning.
- **Plumbing:** splitting the ELF (splat), data and `.rodata` sections, the VU code, linker script and link order to get a byte-identical ELF. Days to weeks.

Overall: months of steady agent work plus human review for the whole ELF, about half that for game code only (with libraries left as assembly). That is far less than the "several years solo by hand" a human-only estimate gives, but it's still a project in its own right. The spread is wide until a batch of 256 B–4 KB functions is timed.

## What it means for the port

- **Spot-matching is now cheap and useful (inferred).** For a function the port depends on and whose reading is in doubt, a match proves the reading is exact, and it gives the struct layout as a by-product. The toolchain is ready, and a small function takes minutes.
- **The r5900 interpreter is still the better behaviour check.** It runs the real machine code. A match proves the source; the interpreter proves the results.
- **A full matching decomp does not move `docs/spec.md` forward.** It would be a separate project, and the path to a "recompile for PC" port rather than help for the Bevy one.

## Reproducing

All under `../RLH work/decomp-feasibility/`:

- `scripts/build.sh SRC OBJ`: the matching setup (cc1 from 2.9-991111 at `-O2 -G8`, then the 991111 `as -G0 -EL -mabi=eabi`).
- `scripts/cc.sh COMPILER "FLAGS" SRC OBJ`: any downloaded compiler (the 2.95.x ones run under Wine).
- `scripts/cmp.py ELF OBJ SYMBOL ADDR --len N [--diff|--show]`: compares one function against the ELF, masking relocated fields. It prints instructions that differ in place plus an order-aware similarity.

Machine changes made for this: added the `i386` dpkg architecture and installed `wine32:i386` (to run the 2.95.x Windows builds). There's a Wine prefix in the folder above (about 640 MB). Delete the folder to clean up; `apt remove wine32:i386` undoes the package.
