/* atomic_render_additive 0x1cff40: byte for byte the original's (match_check.py: MATCH, 2026-11-13, written).
 * Draws a world in the additive pass: sets RenderWare's shade mode to Gouraud
 * (state 7 = 2), state 19 = 1, the texture filter to nearest (5 = 1) and culling to back faces (20 = 2), renders the
 * world, then puts culling back to none (20 = 1) (verified from the words; the state numbers are RenderWare's and
 * their roles are inferred from the RW 3.x enums, state 19's open). */
#include "world.h"
#include "renderware.h"

void atomic_render_additive(void *world)
{
    RwRenderStateSet(7, 2);
    RwRenderStateSet(19, 1);
    RwRenderStateSet(5, 1);
    RwRenderStateSet(20, 2);
    RpWorldRender(world);
    RwRenderStateSet(20, 1);
}
