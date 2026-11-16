/* atomic_render_additive 0x1cff40: byte for byte the original's (match_check.py: MATCH, 2026-11-13, written).
 * Draws a world in the additive pass: sets the shade mode to Gouraud, state 19 to 1, perspective-correct
 * texturing on and culling to back faces, renders the world, then puts culling back to none (verified from the
 * words; the state numbers are RenderWare's, and state 19's meaning is open). */
#include "world.h"
#include "renderware.h"

void atomic_render_additive(void *world)
{
    RwRenderStateSet(rwRENDERSTATESHADEMODE, rwSHADEMODEGOURAUD);
    RwRenderStateSet(19, 1);
    RwRenderStateSet(rwRENDERSTATETEXTUREPERSPECTIVE, 1);
    RwRenderStateSet(rwRENDERSTATECULLMODE, rwCULLMODECULLBACK);
    RpWorldRender(world);
    RwRenderStateSet(rwRENDERSTATECULLMODE, rwCULLMODECULLNONE);
}
