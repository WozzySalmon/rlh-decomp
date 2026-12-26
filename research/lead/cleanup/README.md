# The clean-up of 2026-12-25

Scripts used to take compiler tricks out and to tidy the code. Each change was kept only when the compiled code stayed the
same. Run them from anywhere; they keep their files in `/tmp/rlh-cleanup/` (make it first).

- `edges.py`: looks for rough edges: a variable with two names, the same inline helper or structure in several files,
  comments about tricks a file no longer has.
- `simp.py`: tries to simplify each odd construct (a cast that changes nothing, a field reached by a hand-made offset, a
  `do { } while (0)`), one at a time.
- `uni.py`: compiles every file with `struct X *` and `X *` made one type, and lists the files whose code changes.
- `conv.py`, `conv3.py`, `helpers.py`: move an inline helper written in many files into a header, file by file.
- `climb.py`, `tv.py`, `side.py`: score versions of a function from the compiler's text, climb over lists of options, and
  print ours beside the original's.

## What took 16 functions out of the forced list

- **A small record's second field.** This compiler puts the load or store of a small variable of its own into a branch's
  delay slot, but never that of a small record's second field (`text_pen.y`, `missile_lamp_alpha.bright`,
  `screen_capture.raster`): it takes two words there. `volatile` had the same effect, which is why it "worked".
- **`X *` and `struct X *` are two types to this compiler**, so two stores through them may change places. Spelling a field
  the same way as the one it is stored beside fixed the order (`ScoutSpawnerData.host`, `HierarchyRecord.upper`,
  `MeshHeader`). With one spelling everywhere, 3 of 2,629 files change, so the original had one type.
- **A copy helper that takes floats** (`vec3_from_floats`): x goes to the target's own offset, y and z through its address.
- **Rows written with `*p++ = ...`** give three pointers a row in a loop, one of them worked out again each time
  (`bolt_instance_setup`, as `particle_upload`).
- **Numbers written where they are used:** the compiler lifts the ones used twice out of the loop itself
  (`inv_weapons_draw`).
- **A global another function waits on in a loop is `volatile` itself** (`sound_sync_pending`).
- **Look at what the checker leaves out.** `match_check.py` said MATCH for a file whose second routine had grown too long to
  be compared. It fails now.

## The 18 that were left

Each had a `volatile` that is probably the original's own (inferred). The owner had GPT-6.3 Astra rule on them (2026-12-26,
`research/lead/astra/volatile_ruling.md`): 17 count as plain C, and `translucent_draw_section` stays forced, since four words
are too little to tell by. What the ruling changed in the code:

- **Packets:** only the 32-bit words of `PacketQuad` are volatile (`packet.h`), not the whole quad. That one declaration
  replaced the volatile quads of six renderers, `VOLATILE_QUAD` and particle_upload's own view.
- **vec3_normalize_xyzw_inline** needs no `volatile`: a 16-byte word that its asm says it reads and writes also matches.
- **Comments that gave a wrong reason are corrected.** "An empty slot after a jump shows a volatile store" holds in
  static_bridge and particle_upload. In four others the slot is the same without `volatile`, or isn't empty (actor_draw_pass).
