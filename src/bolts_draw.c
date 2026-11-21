/* bolts_draw 0x186150: UNCHECKED (match_check.py: NO MATCH, 38 words differ, ours 158 words, original 158;
 * the matrix base takes s1 where the original has s0, and a few stores keep the scheduler's order). The forced
 * match's notes: the stores sit in the order its scheduler leaves them, the last store and the list load pinned
 * by two empty asm barriers.
 * Testing bolt_pool.active before taking the list keeps the list load below the matrix stores without a barrier.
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
    float zero = 0.0f;
    float one = 1.0f;
    RwMatrix *m = &bolt_matrix;

    /* The store order is shape only: GCC's pre-reload scheduler moves at.z and pos.z up to the head of the
       run. Testing bolt_pool.active, instead of a local list, keeps the load of the list below the stores. */
    m->pos.x = zero;
    m->right.x = one;
    m->flags |= 0x20003;
    m->up.y = one;
    m->up.x = zero;
    m->right.z = zero;
    m->right.y = zero;
    m->at.y = zero;
    m->at.x = zero;
    m->up.z = zero;
    m->pos.z = zero;
    m->at.z = one;
    m->pos.y = zero;
    if (bolt_pool.active != 0) {
        list = bolt_pool.active;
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
