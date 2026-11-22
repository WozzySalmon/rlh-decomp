/* bolts_draw 0x186150: byte for byte the original's (match_check.py: MATCH, 2026-11-22).
 * Draws the active bolts: resets the identity matrix it hands the pipeline, and with any bolt active sets the
 * render states (saving the old), runs the bolt pipeline over the list with the true clippers off, and restores
 * the states; returns 0 (verified). */
#include "bolt.h"
#include "renderware.h"

int bolts_draw(void)
{
    int saved[7];
    Bolt *list;
    int tl_clipper, ts_clipper, count;
    PipelineStash *stash;

    /* The original uses RenderWare's RwMatrixSetIdentityMacro (do/while(0) with chained stores). */
    do {
        bolt_matrix.right.x = bolt_matrix.up.y = bolt_matrix.at.z = 1.0f;
        bolt_matrix.right.y = bolt_matrix.right.z = bolt_matrix.up.x = 0.0f;
        bolt_matrix.up.z = bolt_matrix.at.x = bolt_matrix.at.y = 0.0f;
        bolt_matrix.pos.x = bolt_matrix.pos.y = bolt_matrix.pos.z = 0.0f;
        bolt_matrix.flags |= 0x20003;
    } while (0);
    list = bolt_pool.active;
    if (list != 0) {
        RwRenderStateGet(rwRENDERSTATEZTESTENABLE, &saved[0]);
        RwRenderStateGet(rwRENDERSTATEZWRITEENABLE, &saved[1]);
        RwRenderStateGet(rwRENDERSTATECULLMODE, &saved[2]);
        RwRenderStateGet(rwRENDERSTATESRCBLEND, &saved[3]);
        RwRenderStateGet(rwRENDERSTATEDESTBLEND, &saved[4]);
        RwRenderStateGet(rwRENDERSTATEVERTEXALPHAENABLE, &saved[5]);
        RwRenderStateGet(rwRENDERSTATETEXTUREFILTER, &saved[6]);
        RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 1);
        RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 0);
        RwRenderStateSet(rwRENDERSTATECULLMODE, rwCULLMODECULLNONE);
        RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDSRCALPHA);
        RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDONE);
        RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 1);
        RwRenderStateSet(rwRENDERSTATETEXTUREFILTER, rwFILTERLINEAR);
        RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 0);
        RwRenderStateSet(rwRENDERSTATETEXTURERASTER, 0);
        tl_clipper = rwsky_get_true_tl_clipper();
        ts_clipper = rwsky_get_true_ts_clipper();
        bolt_pool.draw_list = list;
        stash = rw_im3d_get_stash();
        stash->stride = 0x90;
        stash->matrix = &bolt_matrix;
        stash->pipeline = bolt_pool.pipeline;
        stash->primitive = 6;
        stash->vertices = list;
        stash->unknown_0c = 0;
        stash->unknown_34 = 0;
        count = 0;
        do {
            list = list->next;
            count++;
        } while (list != 0);
        stash->count = count;
        stash->count_38 = count;
        stash->index_count = count;
        rwsky_select_true_tl_clipper(0);
        rwsky_select_true_ts_clipper(0);
        RxPipelineExecute(bolt_pool.pipeline, &stash->unknown_0c, 1);
        rwsky_select_true_tl_clipper(tl_clipper);
        rwsky_select_true_ts_clipper(ts_clipper);
        RwRenderStateSet(rwRENDERSTATEZTESTENABLE, saved[0]);
        RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, saved[1]);
        RwRenderStateSet(rwRENDERSTATECULLMODE, saved[2]);
        RwRenderStateSet(rwRENDERSTATESRCBLEND, saved[3]);
        RwRenderStateSet(rwRENDERSTATEDESTBLEND, saved[4]);
        RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, saved[5]);
        RwRenderStateSet(rwRENDERSTATETEXTUREFILTER, saved[6]);
    }
    return 0;
}
