/* overlay_atomic_render 0x183c70: draws an atomic through the overlay pipeline: records the record to draw, swaps the overlay pipeline into the atomic, sets render state 20, calls the atomic's own render function and puts its pipeline back; returns 0 (verified). */
#include "overlay.h"

int overlay_atomic_render(RpAtomic *atomic, OverlayFlashes *source)
{
    void *saved = atomic->pipeline;

    overlay_source = source;
    atomic->pipeline = overlay_pipeline;
    RwRenderStateSet(20, 1);
    atomic->render(atomic);
    atomic->pipeline = saved;
    return 0;
}
