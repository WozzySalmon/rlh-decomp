/* overlay_atomic_render 0x183c70: Draws an atomic through the overlay pipeline: records the record to draw, swaps the
 * overlay pipeline into the atomic, turns culling off, calls the atomic's own render function and puts its pipeline
 * back; returns 0 (verified). */
#include "overlay.h"

int overlay_atomic_render(RpAtomic *atomic, OverlayFlashes *source)
{
    void *saved = atomic->pipeline;

    overlay_source = source;
    atomic->pipeline = overlay_pipeline;
    /* the cast call is the nudge: called as a function with no result, as the original does */
    ((void (*)(int, int))RwRenderStateSet)(rwRENDERSTATECULLMODE, rwCULLMODECULLNONE);
    atomic->render(atomic);
    atomic->pipeline = saved;
    return 0;
}
