/* static_overlay_draw 0x1839e8: draws the static overlay: stores its arguments (two 8-byte vectors, two ints and the float x 128.1 as an int) where the pipeline's callbacks read them; with no pipeline returns 1; else rebuilds an identity matrix, sets the render states (saving the old), runs the pipeline with the true tl clipper off, restores them and returns 0 (verified). */
#include "overlay.h"

int static_overlay_draw(RwV2d *a, RwV2d *b, int c, int d, float alpha)
{
    int saved[7];
    int tl_clipper;
    PipelineStash *stash;

    alpha = alpha * 128.1f;
    static_overlay_a = *a;
    static_overlay_b = *b;
    static_overlay_alpha = (int)alpha;
    static_overlay_c = c;
    static_overlay_d = d;
    if (static_overlay_pipeline == 0)
        return 1;
    static_overlay_matrix.pos.x = 0.0f;
    static_overlay_matrix.right.x = 1.0f;
    static_overlay_matrix.flags |= 0x20003;
    static_overlay_matrix.at.z = 1.0f;
    static_overlay_matrix.up.y = 1.0f;
    static_overlay_matrix.up.x = 0.0f;
    static_overlay_matrix.right.z = 0.0f;
    static_overlay_matrix.right.y = 0.0f;
    static_overlay_matrix.at.y = 0.0f;
    static_overlay_matrix.at.x = 0.0f;
    static_overlay_matrix.up.z = 0.0f;
    static_overlay_matrix.pos.z = 0.0f;
    static_overlay_matrix.pos.y = 0.0f;
    RwRenderStateGet(6, &saved[0]);
    RwRenderStateGet(8, &saved[1]);
    RwRenderStateGet(20, &saved[2]);
    RwRenderStateGet(10, &saved[3]);
    RwRenderStateGet(11, &saved[4]);
    RwRenderStateGet(12, &saved[5]);
    RwRenderStateGet(9, &saved[6]);
    RwRenderStateSet(6, 0);
    RwRenderStateSet(8, 0);
    RwRenderStateSet(10, 5);
    RwRenderStateSet(11, 6);
    RwRenderStateSet(12, 1);
    RwRenderStateSet(9, 2);
    tl_clipper = rwsky_get_true_tl_clipper();
    stash = rw_im3d_get_stash();
    stash->matrix = &static_overlay_matrix;
    stash->vertices = 0;
    stash->unknown_0c = 0;
    stash->unknown_34 = 0;
    stash->pipeline = static_overlay_pipeline;
    stash->primitive = 6;
    stash->index_count = 1;
    stash->stride = 1;
    stash->count = 1;
    stash->count_38 = 1;
    rwsky_select_true_tl_clipper(0);
    RxPipelineExecute(static_overlay_pipeline, &stash->unknown_0c, 1);
    rwsky_select_true_tl_clipper(tl_clipper);
    RwRenderStateSet(6, saved[0]);
    RwRenderStateSet(8, saved[1]);
    RwRenderStateSet(20, saved[2]);
    RwRenderStateSet(10, saved[3]);
    RwRenderStateSet(11, saved[4]);
    RwRenderStateSet(12, saved[5]);
    RwRenderStateSet(9, saved[6]);
    return 0;
}
