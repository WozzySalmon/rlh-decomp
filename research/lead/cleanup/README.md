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

## The 18 that are left

Each has a `volatile` that is probably the original's own (inferred): packets built on the stack, the VU0 blocks, a local
nothing reads, the effects' matrices. Without it none matches, and a search of thousands of versions of five of them came no
closer. Whether they count as plain C is the owner's to say.
