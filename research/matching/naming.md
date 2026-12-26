# Naming the structure fields (2026-12-25)

Small scripts used to go through every placeholder field (`word_32`, `unknown_1c`). `ROOT` is a checkout, by its full path.

- `left.py ROOT OUT.json`: the placeholders still there, with their comments.
- `uses.py OUT.json USES.json ROOT`: where the code uses each one by name.
- `stale.py ROOT`: comments that still mention a placeholder no code has. Names like `f20` or `w21` in its output are
  registers and old batch numbers.
- `syn.py ROOT N`: compile errors of every file, a few seconds. One is always there: `water_ripple_mesh.c:54`.
- `layout.py ROOT OUT.json`: every structure's size; a rename changes none.

A rename is proven by `../variants/check.sh`: every file must still compile to the same code. "Nothing uses it by name" is
only that: code can also read a word by its offset (`*(float *)(data + 0x60)`), and another record's view can name it.
Two such notes were wrong (`Creature.fade_in`, `AiInfo.help_health`), found by looking for the offset as well.
