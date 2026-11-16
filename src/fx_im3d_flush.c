/* fx_im3d_flush 0x189dc8: byte for byte the original's (match_check.py: MATCH, 2026-11-12, written).
 * Submits the immediate-mode 3D queue as one triangle list and clears it. It draws nothing when the queued vertex
 * count is outside 1..198 or when no source was recorded for the queue. Otherwise it restores the texture and two
 * more render states the source holds, transforms the queued vertices with rw_im3d_transform and, when it accepts
 * them, draws primitive 3 (a triangle list) and ends the batch.
 * Either way the queue's count and source are cleared (verified from the words; the render states' meanings
 * inferred: state 1 is the texture's raster, so a source with no raster still sets that state to 0). */
#include "renderware.h"

void fx_im3d_flush(void)
{
    int count;

    if ((unsigned int)(fx_im3d_vertex_count - 1) < 199 && fx_im3d_source != 0) {
        if (fx_im3d_source->raster != 0) {
            RwRenderStateSet(rwRENDERSTATETEXTURERASTER, fx_im3d_source->raster->texture);
            RwRenderStateSet(rwRENDERSTATETEXTUREADDRESSU, fx_im3d_source->raster->state_58);
            RwRenderStateSet(rwRENDERSTATETEXTUREADDRESSV, fx_im3d_source->raster->state_5c);
        } else {
            RwRenderStateSet(rwRENDERSTATETEXTURERASTER, 0);
        }
        count = fx_im3d_vertex_count;
        if (rw_im3d_transform(fx_im3d_vertices, count, 0, 25) != 0) {
            RwIm3DRenderPrimitive(3);
            RwIm3DEnd();
        }
    }
    fx_im3d_vertex_count = 0;
    fx_im3d_source = 0;
}
