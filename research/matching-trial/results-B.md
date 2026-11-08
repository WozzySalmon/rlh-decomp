# Matching trial results, batch B (2026-11-08)

| function | bytes | result | minutes | check runs | notes |
|---|---|---|---|---|---|
| matanim_models | 48 | MATCH | 1 | 1 | Tail call: `set_ambient_colour(0, 1.0f, 1.0f, 1.0f); matanim_section(31);` matched first try. |
| journal_entry_message | 92 | MATCH | 1 | 2 | Entity data block at actor+360 read through a local struct; first try was off only because I wrote the pad as 0x68 instead of 68 decimal (the id is at actor+428). |
| platform_stop_point | 132 | MATCH | 1 | 2 | Same shape as platform_stop_position but void, with a null-stop early return. The struct copy `*out = *p` made ldl/ldr/sdl/sdr; copying `x`, `y`, `z` one float at a time gave the target's lwc1/swc1. |
| journal_goals_input | 232 | MATCH (tool caveat) | 3 | 3 | 57 of 58 instructions match; check.sh says LENGTH DIFFERS only because cmp.py drops our trailing delay-slot nop (objdump shows `jr ra; nop` at +0xe0/+0xe4, same as the target). Needed: this file's three gp-relative statics (stick fresh flag, frames, first row), and reading the stick and button words through `pad_ports[0].analog[1]` / `.word_108` instead of the `journal_stick_y` / `pad_pressed` AT-externs. |
| inventory_weapons_refresh | 344 | MATCH | 4 | 5 | Item index read directly from `inventory_menu`, the +0x1c flag and weapon index through a pointer set just before the final if (gives the hi in s2 plus a v1 temp); the final `if (entry) send` written out in both branches to get the duplicated tail calls. |

## Lessons
- Compare against the source file's sibling for the same pad/global: the AT-extern aliases (`pad_pressed`, `journal_stick_y`) produce `lui`+absolute loads; the original used a base+offset into `pad_ports[0]` (`addiu v0,a1,-576` then `lw 284(v0)`). When the target shows a repeated `addiu reg,base,-N` followed by field loads, access the struct member, not the alias.
- Struct assignment of an `RwV3d` makes ldl/ldr/sdl/sdr; copying the members individually gives lwc1/swc1 (what the original had).
- A mismatch of a single immediate offset is often my own decimal/hex slip; check first.
- Tail calls duplicate: when the target has the same `j callee` epilogue in two branches (each with its own restore of ra/s regs), write the `if (x) call()` inside each branch instead of merging after an if/else.
- Which accesses go through a pointer local and which through the global name changes where the `lui` is hoisted: a pointer taken late (just before its uses) kept hi in a callee-saved reg and made a v1 temp, as the target had.
- Leading `lui` placed in a branch delay slot of an earlier loop is just the scheduler filling slots from the next block; do not try to reproduce it directly.
- check.sh caveat: a function ending in `jr ra; nop` (unfilled delay slot) reports LENGTH DIFFERS by one because cmp.py strips ours' trailing nop; verify with `mips-linux-gnu-objdump -d -EL <name>.o`.
