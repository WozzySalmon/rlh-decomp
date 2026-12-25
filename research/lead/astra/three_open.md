# Three owner decisions

All scratch paths below are relative to build/astra/c/. No tracked file changed. Both menu candidates also built with the normal scripts/build.sh. I did not run replays or a project-wide header regression.

## menu_view_init

**I recommend allowing constructors for this generated start-up function.** The compiler emits the two sets of empty model loops, the label clearing loops and the camera reset itself. This version explains the code without inventing debug calls. The owner would need to allow actual C++ syntax here, including constructors and simple inheritance.

Use result/menu_view_init.c with the local copies result/ingame_menu.h and result/ui_draw.h. It uses BUILT_AS_CXX, STATIC_INIT and a file-specific MENU_CONSTRUCTORS switch. The headers give the start-up file arrays of rows and constructors, leaving the existing flat page views for other files. No changes to the compiler, flags, build script or shared files.

Verified in menu_view_init/a.cc.lreg and m6/a.cc.lreg, the original attempt gives the origin address 3 references over length 42 and the shared integer 1 three over 44. Create the zero vector first, set clump and playing, then copy the vector. These lengths reverse and every instruction matches. The rest of the constructor stores keep their order.

Inferred from offsets and values, the block at 0x2e1b30 is an AnimState. The enum at +0 is group 256, +0x10 is clip 167, +0x18 is ANIM_LOOP_FLAG. It fits the existing type down to upper_record at +0x60. The first 110 objects likely start at 0x2e1bc0, correcting the starting file's guess of 0x2e1c00. hud_object.c identifies 110 MenuModel records there and 110 × 0xd0 ends at hud_reticle_matrix (0x2e7520). The empty loop has no address to verify. The exact class definitions, the member inside a page model and original assignment order are open.

For comparison, alt/menu_view_init.c with only alt/ingame_menu.h is a C transcription. It also matches. The vector change fixes the opening and giving each text loop its own next outer counter fixes the remaining register swaps. It retains four DEBUG_STUB() calls for model loop alignment from src/, which have no independent source evidence here. I would choose the constructor version. The C version is only a fallback if that existing alignment convention is acceptable.

## automap_material_whiten

**Keep start/automap_material_whiten.c, two words off.** The specular and ambient stores trade places. Verified in the scheduling dumps, the plain stores to ambient and read of alpha use offsets 12 and 7 of the same pointer, so GCC can move them independently. The diagnostic version orders those accesses in both passes. Making the entire material volatile instead makes the final colour copy call memcpy, and putting a loop boundary around ambient leaves the return move too late. RenderWare passes the material and a null context here. I found no independent reason for the callback to treat only some of its memory accesses as volatile. The exact source is open.

## bolt_spawn

**Keep src/bolt_spawn.c, four words off.** The starting file's comment describes that checked-in version. The actual start/bolt_spawn.c differs at ten words, all uses of a0 for the pool where the original uses a1.

Verified in self/a.i.lreg, the extra load (52) and store (54) both survive register assignment. In self/a.i.greg register 4 (a0) holds the load and the store is deleted. In self/a.i.flow2 the load is deleted too. The pool has already taken a1. An unused records read vanishes by the first jump dump (bread/a.i.jump), too early. A range check retained instructions, and 420 insert variants using direct and indirect head updates, helpers and references yielded no match. The self-assignment shows one way to occupy a0 late enough. It does not identify a missing source statement. I found no meaningful update that gives this result.

## Verified match_check.py output

The diagnostic files only reproduce the excluded tricks. They are not landing candidates.

```
build/astra/c/result/menu_view_init.c: menu_view_init: MATCH (132 words, 7 addresses right)
build/astra/c/alt/menu_view_init.c: menu_view_init: MATCH (132 words, 7 addresses right)
build/astra/c/diagnostic/automap_material_whiten.c: automap_material_whiten: MATCH (19 words, 0 addresses right)
build/astra/c/start/automap_material_whiten.c: automap_material_whiten: NO MATCH (2 word(s) differ, ours 19 words, original 19, first at +0x18)
build/astra/c/start/bolt_spawn.c: bolt_spawn: NO MATCH (10 word(s) differ, ours 60 words, original 60, first at +0x14)
src/bolt_spawn.c: bolt_spawn: NO MATCH (4 word(s) differ, ours 60 words, original 60, first at +0x38)
build/astra/c/diagnostic/bolt_spawn.c: bolt_spawn: MATCH (60 words, 3 addresses right)
```
