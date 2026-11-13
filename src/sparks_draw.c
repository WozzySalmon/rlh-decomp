/* sparks_draw 0x1c5568: draws the live spark bursts as immediate-mode geometry:
 * one line list of eight vertices per burst (a streak's four trail segments)
 * or a triangle list of six (a mote's quad), bound to the burst's raster.
 * The render states set once are the blend and depth ones; the burst's own
 * raster is bound per burst (state 1) and unbound again at the end, and
 * gs_reg_set's register 0 is opened and closed around the loop.
 * The pool is walked as addresses in ints: the original's bounds test is
 * signed (slt, not sltu, verified against its words), and its loop is a
 * do-while with the step in the condition. */
#include "fx.h"
#include "renderware.h"
#include "hud.h"

void sparks_draw(void)
{
    int end;
    int burst;
    Im3DVertex *v;
    int count;

    RwRenderStateSet(7, 2);
    RwRenderStateSet(6, 1);
    RwRenderStateSet(8, 0);
    RwRenderStateSet(12, 1);
    RwRenderStateSet(10, 5);
    RwRenderStateSet(11, 6);
    RwRenderStateSet(9, 2);
    RwRenderStateSet(8, 0);
    gs_reg_set(1, 0);
    burst = (int)spark_bursts;
    end = burst + 32 * (int)sizeof(SparkBurst);
    do {
        SparkBurst *b = (SparkBurst *)burst;

        if (b->life <= 0)
            continue;
        RwRenderStateSet(1, (int)b->raster);
        v = (Im3DVertex *)b->particle->segments;
        if (!b->mote)
            count = b->active * 8;
        else
            count = b->active * 6;
        if (rw_im3d_transform(v, count, 0, b->raster != 0)) {
            if (!b->mote)
                RwIm3DRenderPrimitive(1);
            else
                RwIm3DRenderPrimitive(3);
            RwIm3DEnd();
        }
    } while ((burst += (int)sizeof(SparkBurst)) < end);
    gs_reg_set(1, 1);
    RwRenderStateSet(8, 1);
}
