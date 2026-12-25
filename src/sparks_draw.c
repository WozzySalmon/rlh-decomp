/* sparks_draw 0x1c5568: byte for byte the original's (match_check.py: MATCH, 2026-12-24, since it is written
 * plainly, a for loop that reaches each burst as (spark_bursts + i)->).
 * Draws the live spark bursts as immediate-mode geometry:
 * one line list of eight vertices per burst (a streak's four trail segments)
 * or a triangle list of six (a mote's quad), bound to the burst's raster.
 * The render states set once are the blend and depth ones; the burst's own
 * raster is bound per burst (state 1) and unbound again at the end, and
 * gs_reg_set's register 0 is opened and closed around the loop. */
#include "fx.h"
#include "renderware.h"
#include "hud.h"

void sparks_draw(void)
{
    int i;
    Im3DVertex *v;
    int count;

    RwRenderStateSet(rwRENDERSTATESHADEMODE, rwSHADEMODEGOURAUD);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 1);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 0);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 1);
    RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDINVSRCALPHA);
    RwRenderStateSet(rwRENDERSTATETEXTUREFILTER, rwFILTERLINEAR);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 0);
    gs_reg_set(1, 0);
    for (i = 0; i < 32; i++) {
        if ((spark_bursts + i)->life <= 0)
            continue;
        RwRenderStateSet(rwRENDERSTATETEXTURERASTER, (int)(spark_bursts + i)->raster);
        v = (Im3DVertex *)(spark_bursts + i)->particle->segments;
        if (!(spark_bursts + i)->mote)
            count = (spark_bursts + i)->particle_count * 8;
        else
            count = (spark_bursts + i)->particle_count * 6;
        if (rw_im3d_transform(v, count, 0, (spark_bursts + i)->raster != 0)) {
            if (!(spark_bursts + i)->mote)
                RwIm3DRenderPrimitive(1);
            else
                RwIm3DRenderPrimitive(3);
            RwIm3DEnd();
        }
    }
    gs_reg_set(1, 1);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 1);
}
