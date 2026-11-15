# Matching the instance callbacks, batch rfam1

The lead's family task: `model_instance_setup`, `fx_instance_setup`, `overlay_node_instance`,
`fx_static_node_instance`, `fx_pipeline_node_instance`. Their bodies are one piece of code, verified word for
word by r794, so this batch worked the family on `model_instance_setup` only (238 words, no prefix, the
cheapest of the five). **No match, and nothing is kept**: all five `src/` files are byte-identical to their
starting state (`model_instance_setup.c` from `build/pass2/rfam1/model_instance_setup.c.orig`).

| function | before | after | match_check runs | what is left |
|---|---|---|---|---|
| model_instance_setup | NO MATCH 234 | put back (best 172) | 6 | One register allocation plus two scheduling facts. Best files: `build/pass2/rfam1/q_c1.c` (172), `q_e1.c` (203, the lookup's exact shape), `g_h.c` (179, plain C with no nudge). |
| fx_instance_setup | NO MATCH 235 | unchanged | 1 | Same body; r701's best (232) is the furthest anyone got on it. |
| overlay_node_instance | NO MATCH 234 | unchanged | 1 | Same body; r700's best (177). |
| fx_pipeline_node_instance | NO MATCH 170 | unchanged | 1 | Same body plus the one-`jal` lookup layout r628 solved (best 152); its three 8-byte pads and the register rotation are what is left. |
| fx_static_node_instance | NO MATCH 385 | unchanged | 1 | Same body plus the growth block, a separate problem (r794). Last of the five. |

This tree started with `model_instance_setup.c` 234 words off, 233 words to the original's 238. The best
attempt is 172 words, and `q_e1.c` is the right length and has the lookup word for word but for registers.

## What this batch found

New, each checked against the words. The three files named are in `build/pass2/rfam1/`, with `cmp.py --show`
dumps beside them.

1. **The lookup's one-call form plus a store-killing barrier gives the original's layout.** r701's form
   (`base`/`count` in the two arms, one `rwsky_mesh_instance_cache_ensure_size(base, count)` after them) in
   `q_e1.c` produces the original's block from +0x28: the atomic arm, `beq zero,zero` to the geometry arm's
   `jal`, the base in that jump's delay slot, the geometry arm out of line, its base in the `jal`'s delay
   slot, and the `instance->mesh` store in the morph-count branch's delay slot. Against the original only
   the registers differ there (geometry t1 against a2, the offset in v1 against a0), and the global comes
   out absolute (`lui`/`lw`) as in the original. This is the first time this block has been word for word.
2. **The arms' `lw v0,96(a2)` are a CSE across the `instance->mesh` store, and an empty `asm` kills it.**
   Without a nudge, cc1 loads `geometry->mesh` once before the branch and reuses the register in both arms;
   the original loads it again in each arm. `asm volatile("" ::: "memory");` at the start of each arm (a
   nudge, commented in `q_e1.c`) gives the original's two loads. The same nudge placed after the store
   instead (the `slot` form, before the one-call form) also works but then pins the store before the branch
   instead of into its delay slot.
3. **The morph constant's position is sched2's, and the three barrier placements trade it against the
   store.** With a barrier after the store (`q_c1.c`) or after the store and in both arms (`q_f1.c`) the
   `addiu v0,zero,1` lands at +0x38 next to its compare, as the original has it; with the barriers only
   inside the arms (`q_e1.c`) sched2 hoists it to +0x4, one word before the prologue saves, where the
   original has none. With `-fno-schedule-insns2` the same C puts it next to the compare, so only the
   scheduler moves it. `q_f1.c` is the one that gets both the prologue and the constant right, and it loses
   the store's delay slot and adds an alignment pad. A C shape that gets all three at once is what is open.
4. **The change block's two `flags | 8` sites and the arec block's two `flags | 4` sites are cross-jumped in
   the original** into one store each (+0x138 and +0x1a4, reached by `bne`/`bnel` with the flags load in the
   delay slot). Ours keeps a store per site, and the whole block's registers rotate from `packed`/`flags`.
5. **The lock block's flags load is shared in the original**: one `lw v0,20(s2)` in the `& 1` branch's delay
   slot, both arms computing off it, one store at +0x168. Ours loads and stores per arm. Writing the flags
   into a local across the arms is worse (228 by cmp.py), so this is a cross-jump or evaluation-order fact.
6. Smaller, exact: the clear block's order (`sh zero,12(t1)` between the `-2` load and the `and`); the
   `render_camera` %hi kept in s1 and rematerialized at +0x200; the `visible = 2` store in
   `rw_bounding_sphere_world`'s delay slot with `addiu v0,zero,2` before `daddu s0,sp,zero`; the sphere
   floats `$f7,$f6,$f5,$f8` against ours `$f6,$f5,$f8,$f7`; the frustum loop's last block one word long,
   with `beq` and `addiu a0,a0,20` in its delay slot where ours has `beql` with the mesh load there.

## How to judge an attempt here

The in-place count is dominated by the first one-word shift, so it moves against the shape: `q_e1.c` is 203
and its lookup is the original's, `q_c1.c` is 172 and its lookup is not. Judge by the runs of `!` in
`cmp.py --show`, keep the total at the original's 238 words, and prefer a nudge-free attempt (`g_h.c`, 179)
when the nudge only buys shape.

## Recommendation for the lead

One more batch on `model_instance_setup` only, started from `q_e1.c`, to find the C or the nudge that also
puts the morph constant next to its compare (item 3). That is one word plus a register rotation, and it
would leave the lock block (item 5), the two cross-jumps (item 4) and the frustum loop's delay slot. If it
does not get under 60, the family is a permuter job: five batches have now tried it, 10 match_check runs
between them before this one, and all stopped at the same wall, one register allocation that every block's
shape feeds into.
