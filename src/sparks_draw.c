/* sparks_draw 0x1c5568: byte for byte the original's (match_check.py: MATCH, 2026-11-15, since the pool's address
 * is formed in $3 and copied to the loop's index (a nudge pin) and the loop's step stays in its condition
 * (decomp-permuter)).
 * Draws the live spark bursts as immediate-mode geometry:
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
    register int pool asm("$3");   /* nudge: the original forms the pool's address in $3 (lui v1 / addiu
                                     * v1,v1 / daddu s0,v1,zero at +0x84); written plainly this compiler builds it
                                     * in $2, or straight into the index with no copy. Set and read in two
                                     * statements with no call between, so no value lives in it across a call. */

    RwRenderStateSet(rwRENDERSTATESHADEMODE, rwSHADEMODEGOURAUD);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 1);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 0);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 1);
    RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDINVSRCALPHA);
    RwRenderStateSet(rwRENDERSTATETEXTUREFILTER, rwFILTERLINEAR);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 0);
    gs_reg_set(1, 0);
    pool = (int)spark_bursts;
    burst = pool;
    end = burst + 32 * (int)sizeof(SparkBurst);
    do {
        SparkBurst *b = (SparkBurst *)burst;

        if (b->life <= 0)
            continue;
        RwRenderStateSet(rwRENDERSTATETEXTURERASTER, (int)b->raster);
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
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 1);
}
