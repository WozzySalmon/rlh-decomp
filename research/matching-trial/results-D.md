# Matching trial, results D (2026-11-08)

| function | bytes | result | min | runs | notes |
|---|---|---|---|---|---|
| movie_run_playback | 72 | CLOSE 6-of-18 differ | ~12 | ~16 | Same instructions, only the argument-setup scheduling differs: target emits lui a0, lui a2, lui a1/lw a1, addiu a2, jal, addiu a0; ours hoists the lw first. Tried arg order, types, locals, volatile, static arrays, string literals, K&R decl: no change. |
| movie_audio_start | 112 | MATCH | ~3 | 2 | sceSdRemote takes 7 int args (EE passes args 5-7 in t0-t2); size rounded with `(m->size / 1024) * 1024` (signed divide gives the addiu 1023/movn/sra/sll). First compile matched. |
| wave_add_far_alt | 264 | CLOSE 12 differ (ours 65 instr, target 66) | ~15 | ~14 | Matched through the free-list pop, 128-byte ld/sd template copy and the unaligned 64-byte matrix copy. Differs only in the tail: target reloads `active` (lw twice, bnel) after storing ring->next; ours CSEs to one load (beq). Could not find a source shape that forces the reload (volatile gives 3 loads, type changes had no effect). |
