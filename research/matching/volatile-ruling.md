# Astra ruling on the remaining object qualifiers

## Recommendation to the owner

Count 17 of the 18 as plain C, using the common packet word view below for the seven packet routines, and keep `translucent_draw_section` apart as unresolved. Keep the three widely used math helpers plain and switch the fourth, `vec3_normalize_xyzw_inline`, to the matching unqualified quadword version. The comments overstate what delay slots prove, and I found no case where I could confidently say the programmer would never have written the qualifier.

## Findings

ORIGINAL is an inference about a qualified access, possibly through a typedef, field or macro. It does not claim the reconstructed declaration is verbatim. Confidence in an original qualifier is high or medium, or low for an unresolved case. The instruction observations are verified. Code offsets are hexadecimal from function entry, stack and object displacements decimal. The blend row uses the start of the enclosing export. A nop is evidence only where the comparison changes it.

| Function | Ruling | Confidence | Strongest evidence for | Strongest evidence against |
|---|---|---|---|---|
| actor_draw_pass | ORIGINAL | Medium | +13c or +14c supplies 4 to +150, a never-read word at sp+16. A plain scalar disappears and an aligned array retains the write but moves it into the jump slot. The same sentinel occurs in the BSP checks. | A plain aggregate can retain a dead store. The cited empty slot is actually a load at +158 after the jump at +154. The purpose of 4 is open. |
| bsp_insert_polygon | ORIGINAL | High | Duplicate and excessive-count checks both write 4 to sp+160, at +1274 in a branch-likely slot and +12b4. No reader. The debug checks themselves survive, including a conditional write inside the inner loop. | An ordinary aligned array also retains writes, but the compiler hoists the load, uses movz and sinks the inner write. A debugger watch is inferred. |
| fx_mat_bridge | ORIGINAL | Medium | +80/88/94/a0 write sp+0/4/8/12 before +ac lq. The scheduler dump shows the four ordered stores shared with the next routine. | Only eight words change. The floats at +198 through +1d4 need no qualifier, and the quad is private until copied. |
| fx_pipeline_node_render | ORIGINAL | Medium | +f0/f8/104/110 followed by +11c lq duplicates the other effects header sequence with a different surrounding function. | +36c stays nop without the qualifier. The two functions probably share source, so they are correlated evidence. |
| fx_static_node_render | ORIGINAL | High | Word writes at +1f0/1f8/204/208 and +43c/444/44c plus +68c before the jump all fit one qualified word member. Dropping the +68c access puts its store at +694 instead of the gp load. | Qualifying the entire union fails by 62 words. Even qualifying all float and word fields fails by two at +864. The existing selective casts obscure that distinction. |
| overlay_node_render | ORIGINAL | Medium | +dc/e4/ec/fc stores two zeros before both constants and +108 lq. The same word member also fits the mixed header at +1e8. | +354 remains nop in the plain build. Only nine words differ and all cluster in the first header. |
| static_bridge | ORIGINAL | High | +fc branches to +128 with +100 empty. Plain GCC takes the size store into that slot. +128/12c/130/134 then +138 lq fit the common word member. | The second quad at +14c through +158 matches with ordinary floats. Qualifying all quads fails earlier at +88. |
| world_material_bridge | ORIGINAL | Medium | +1d8/1e4/1ec/1f4 before +1f8 lq reproduce the same four-lane order in a different renderer. | Only four words change, starting +1e4. No changed jump slot supports the comment. In isolation this would be weak. |
| particle_upload | ORIGINAL | Medium | +218/220 write packet offsets 8/12. +204 advances s3 before +22c branches with +230 nop. The word view from the six other functions predicts this match, including the ordinary 64-bit tag stores. | Qualifying only the texture raster read at +20c also matches, as does qualifying just the first packet store. A fully qualified destination changes two words at +240. Exact location remains open. |
| anim_compressed_key_add → anim_compressed_key_blend | ORIGINAL | High | Only the second routine uses this block. +350 through +404 populate sp+0…92 in order, +408 starts VU loads, +4f0…508 reload seven full words for halfword outputs. Unqualified GCC narrows them. | The two blend variants likely share a source template. Full-width intermediates could also arise from another unpacking implementation. |
| anim_compressed_key_interpolate | ORIGINAL | High | +10…c4 ordered fills in a 96-byte frame and +1b0…1c8 seven lw after +1ac sqc2. Plain gives 112 bytes and lhu, even with memory clobbers. | The asm interface itself is ambiguous. Keeping qualified data and deleting both memory clobbers still matches both routines. |
| effect_set_matrix | ORIGINAL | High | +cc/d4/dc write position, +e4/e8, +fc/100 and +114/118 reload both sides, then +12c/13c/144 reread position for the call. Qualifying only the matrix fails. | No VU asm in this routine. A shared effects vector type is inferred, and the recovered casts are only one spelling. |
| emitter_spawn | ORIGINAL | High | Four stores at +5c/60/68/6c to sp+64…76, ordered placement at +3f0…3f8, and a real scratch reload at +324 after +320 sqc2. Independently dropping mat, delta, place or random scratch qualification breaks the match. | The random helpers have only register inputs. Removing the qualifier without fixing asm dependencies can itself produce stale values, so that trial alone proves little. |
| player_lockon_move | ORIGINAL | High | +ac/b0 read x,z and +b4/bc write them straight back before +c0 lqc2. +e4…ec reload after +e0 sqc2. A memory clobber cannot explain why unchanged inputs are stored again. | The caller passes a padded vector by address. Different inlining and temporary lifetimes can affect aliasing, as the XYZW result demonstrates. |
| sound_out_of_range | ORIGINAL | High | Nine loads of sp+44, including +184/198/1c4 and +210/234/248, with no intervening writer on the straight comparisons. Even explicit asm output operands do not reproduce repeated reads. | Qualifying all vector fields also matches, so the qualifier may belong to a shared type rather than this local. |
| sound_positional_falloff | ORIGINAL | High | After +6cc sqc2, +6d0/6f0/704/724 reload sp+272, including both sqrt fallback paths. The plain fast path reuses the register. | Only one vector needs it in this reconstruction. Qualifying every SoundVec field fails. Separate fallback expressions could also duplicate arithmetic. |
| translucent_draw_section | CAN'T TELL | Low | +90/94/9c/a0 patch sp+44/60/76/92 around +98 sd. Matches the effects convention and the qualified stores create the required schedule. | Just four changed words, no VU asm or repeated read. The address already goes to the sort at +a8. An ordinary copy with different dependencies remains plausible. |
| water_surface_rebuild | ORIGINAL | High | +6ac/b4/bc stage sp+96…104, +6e4 stores the VU result, +6ec/f4/fc reread it. +770/778/780 and +7d0/d8/e0 show the other mode using sp+48 and t1. Plain passes stale x in both. | The real asm writes through register inputs. A correct memory interface also forces rereads, though the tested forms miss the wider schedule. |

## Header helpers

| Helper | Ruling | Confidence | Strongest evidence for | Strongest evidence against |
|---|---|---|---|---|
| vec3_normalize_inline | ORIGINAL | High | swarm_attack +1e8 and +1f8 overwrite sp+80 twice before +210 lqc2. +1f0 and +204 do the same at sp+84 via v0. All 42 callers discriminate. | Output operands explain the post-asm reloads. Those alone would be weak evidence for the qualifier. |
| vec3_normalize_xyzw_inline | CAN'T TELL, plain replacement verified | Low | bsp_build_from_geometry +518 uses sp+112, +51c/524 use s8+4/8 before +528 lqc2. The other normalizer shares this pattern. | The sole caller matches with a plain u_long128 and a real read/write operand. The original declaration is unidentifiable. |
| vec3_length_inline | ORIGINAL | High | ammo_update +238 forms s0=sp+16. +24c/258/260 use sp+16 and s0+4/8 before +264 lqc2. All 12 callers reject the plain input-operand form. | The asm only reads scratch. A properly described input suffices for semantics and all 12 still match if added alongside the qualifier. |
| vec3_distance_inline | ORIGINAL | High | ambience_for_actor +5c sets s7=sp+32. +1b8…1e0 fill two vectors through sp and s7 before +1e4/1e8 lqc2. All 25 callers discriminate. | Exact layout and addressing are uncertain. A memory clobber with the qualifier still matches 23 callers. |

I found 64 distinct directly calling files, with overlap between groups. I changed one helper at a time and included the test header first to beat indirect includes. Counts below are match_check successes. The operand is read/write for normalization and input for length or distance. The TI column uses a 128-bit scalar, or an array of two for distance, plus the operand.

| Helper | Current | Plain | Plain + memory | Plain + operand | TI + operand | Qualified + memory | Qualified + operand |
|---|---:|---:|---:|---:|---:|---:|---:|
| normalize | 42 | 0 | 0 | 0 | 0 | 37 | 39 |
| normalize_xyzw | 1 | 0 | 0 | 0 | 1 | 1 | 1 |
| length | 12 | 0 | 0 | 0 | 0 | 10 | 12 |
| distance | 25 | 0 | 0 | 0 | 0 | 23 | 0 |

Other headers have no further volatile scratch helper. The packet.h view is used by fx_static_node_render and explicitly recognized in status.py. I found hardware registers, flags, counters and queue fields in movie.h, movie_timer.h, screen.h, sound.h and movie_queue.h. They have different possible external observers and I would not classify them by the local-scratch test. Volatile asm itself is a separate question.

## Verified alternatives

The qualifier-free helper is in `kept/maths.h` with `kept/bsp_build_from_geometry.c`. It uses a 16-byte u_long128, a plain float pointer, and `"+m"(buffer)` with the address now operand 1. TI with a memory clobber or just a register also matches. I prefer the operand because the asm reads and writes the slot. I checked the preprocessed file to ensure this version was active.

```
build/astra/d/kept/bsp_build_from_geometry.c: bsp_build_from_geometry: MATCH (501 words, 13 addresses right)
```

None of the 18 files matched with all disputed data qualifiers removed in my trials. In particular the standalone 208-word add routine already matches but plain blend overflows its 124-word space. The full qualified file matches 332 words. Do not take the partial add line as a win.

The other saved alternative **retains a qualifier**. In `kept/packet.h` only PacketQuad.w is a volatile unsigned int array. The float and doubleword arrays are ordinary. I removed the VOLATILE_QUAD macro, local qualifiers and selective casts, and used the same w view for the two particle writes. This accounts for all eight existing PacketQuad users and independently fits particle_upload. The two controls include bolt_node_render with mixed views and capture_copy_framebuffer with doublewords. A header change would hide these from the source scanner. The case for counting them plain rests on this consistent access pattern, not scanner visibility. Whether the original used a union or a word-writing macro remains open.

```
build/astra/d/kept/bolt_node_render.c: bolt_node_render: MATCH (289 words, 38 addresses right)
build/astra/d/kept/capture_copy_framebuffer.c: capture_copy_framebuffer: MATCH (305 words, 29 addresses right)
build/astra/d/kept/fx_mat_bridge.c: fx_mat_bridge: MATCH (553 words, 85 addresses right)
build/astra/d/kept/fx_pipeline_node_render.c: fx_pipeline_node_render: MATCH (631 words, 96 addresses right)
build/astra/d/kept/fx_static_node_render.c: fx_static_node_render: MATCH (973 words, 151 addresses right)
build/astra/d/kept/overlay_node_render.c: overlay_node_render: MATCH (631 words, 97 addresses right)
build/astra/d/kept/particle_upload.c: particle_upload: MATCH (221 words, 20 addresses right)
build/astra/d/kept/static_bridge.c: static_bridge: MATCH (423 words, 72 addresses right)
build/astra/d/kept/world_material_bridge.c: world_material_bridge: MATCH (591 words, 111 addresses right)
```

## Verification and limits

- I inspected the original instructions in `orig/`, compared unqualified builds in `x/*.diff`, and dumped the passes for both builds in `dumps/<name>/{v,p}/` before testing the alternatives. For static_bridge use the disassembly's actual labels. The aligned comparison suppresses two zero words between +e8 and +f4, so its reported +f8 slot is really +100.
- In fx_mat_bridge's first scheduler dump, stores 114, 117, 122 and 127 have output dependencies across the distinct offsets when qualified. Plain scheduling puts 122 and 127 first. In translucent_draw_section, ordinary store 98 becomes ready after copy 84 and jumps ahead of ready stores 90 and 93. That is a scheduling distinction alone. In particle_upload, delay reorganization moves increment 272 into branch 321 in the ordinary build. These differences drove the type, dependency and pointer tests.
- I compared C and C++ builds, arrays, aligned aggregates, unions, TI backing and loads, inline pointer setters and packet copies, do/while macros, a C++ builder and sound constructor/operator, destination versus cursor qualification, individual qualifying accesses and real asm memory interfaces. The ordinary sound output forms and their getters still miss. For effects I tried matrix fields, alternate copy representations, a column helper, and direct or indexed accesses. The emitter copy helper alone can be unqualified if passed a cast pointer, with the qualified arrays left in place. There is no requirement for every current use of the keyword.
- The address-escape explanation is weak for the two dead locals. Neither address is passed as such in the words. Adding an external call would change the instruction stream. Taking the address locally and using an inlined pointer setter failed. The matrix sort already has a real escaping pointer. The C++ packet tests needed a different cursor increment to compile, which changed unrelated code, so those failures carry little weight.
- Recheck the saved candidates from the root with `python3 scripts/match_check.py -j 5 build/astra/d/kept/*.c` and RLH_DATA set as in the assignment. The local header must precede transitive includes, as in the saved BSP source. I checked preprocessing and the final 10/10 run in `kept.log`. The 18 plain removals are in `plain.log`. Directed tests are recorded in `verify.log`, `finaltests.log`, `end.log`, `norm.log`, `other.log` and `extra.log`. The broken emitter dropcopy probe in end.log was corrected with the explicit pointer cast and rerun separately. Failed compilations are not evidence. I used matching only, with no replay, external lookup or edits outside the requested scratch area.
- The evidence cannot uniquely reconstruct source. In particular, the shared packet view is a testable inference from several functions and controls, not evidence of actual DMA from a stack temporary. The experiments compare this compiler's behavior and do not establish that volatile is a portable substitute for describing inline asm inputs and outputs.
