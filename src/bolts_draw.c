/* bolts_draw 0x186150: draws the active bolts: resets the identity matrix it hands the pipeline, and with any bolt active sets the render states (saving the old), runs the bolt pipeline over the list with the true clippers off, and restores the states; returns 0 (verified). */
#include "bolt.h"
#include "renderware.h"

int bolts_draw(void)
{
    int saved[7];
    Bolt *list;
    Bolt *b;
    int tl_clipper, ts_clipper, count;
    PipelineStash *stash;

    bolt_matrix.pos.z = 0.0f;
    bolt_matrix.right.x = 1.0f;
    bolt_matrix.flags |= 0x20003;
    bolt_matrix.at.z = 1.0f;
    bolt_matrix.up.y = 1.0f;
    bolt_matrix.up.x = 0.0f;
    bolt_matrix.right.z = 0.0f;
    bolt_matrix.right.y = 0.0f;
    bolt_matrix.at.y = 0.0f;
    bolt_matrix.at.x = 0.0f;
    bolt_matrix.up.z = 0.0f;
    bolt_matrix.pos.z = 0.0f;
    bolt_matrix.pos.y = 0.0f;
    bolt_matrix.pos.x = 0.0f;
    list = bolt_pool.active;
    if (list == 0)
        return 0;
    RwRenderStateGet(6, &saved[0]);
    RwRenderStateGet(8, &saved[1]);
    RwRenderStateGet(20, &saved[2]);
    RwRenderStateGet(10, &saved[3]);
    RwRenderStateGet(11, &saved[4]);
    RwRenderStateGet(12, &saved[5]);
    RwRenderStateGet(9, &saved[6]);
    RwRenderStateSet(6, 1);
    RwRenderStateSet(8, 0);
    RwRenderStateSet(20, 1);
    RwRenderStateSet(10, 5);
    RwRenderStateSet(11, 2);
    RwRenderStateSet(12, 1);
    RwRenderStateSet(9, 2);
    RwRenderStateSet(8, 0);
    RwRenderStateSet(1, 0);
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
    b = list;
    do {
        b = b->next;
        count++;
    } while (b != 0);
    stash->index_count = count;
    stash->count = count;
    stash->count_38 = count;
    rwsky_select_true_tl_clipper(0);
    rwsky_select_true_ts_clipper(0);
    RxPipelineExecute(bolt_pool.pipeline, &stash->unknown_0c, 1);
    rwsky_select_true_tl_clipper(tl_clipper);
    rwsky_select_true_ts_clipper(ts_clipper);
    RwRenderStateSet(6, saved[0]);
    RwRenderStateSet(8, saved[1]);
    RwRenderStateSet(20, saved[2]);
    RwRenderStateSet(10, saved[3]);
    RwRenderStateSet(11, saved[4]);
    RwRenderStateSet(12, saved[5]);
    RwRenderStateSet(9, saved[6]);
    return 0;
}
