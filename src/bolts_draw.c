/* bolts_draw 0x186150: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since the stores sit in
 * the order its scheduler leaves them, the last store and the list load pinned by two empty asm barriers).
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
    register RwMatrix *m asm("$16") = &bolt_matrix; /* nudge: the original keeps the matrix base in s0 */

    /* the store order is the original's: GCC's pre-reload scheduler moves
       at.z, the last 1.0f store here, up to the head of the run, which puts it
       just before up.y as the original has it */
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
    /* nudge: without this barrier the scheduler hoists the pos.y store, the
       last use of `zero`, above the at.z/up.y pair */
    asm volatile("" ::: "memory");
    m->pos.y = zero;
    /* nudge: without this barrier the bolt_pool.active load's lui is hoisted
       above that last store */
    asm volatile("" ::: "memory");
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
