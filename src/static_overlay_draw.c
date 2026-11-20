/* static_overlay_draw 0x1839e8: UNCHECKED (match_check.py: NO MATCH, 16 words differ, ours 146 words, original
 * 146; the matrix's address is built in a1 where the original uses a0, and the zero stores of the matrix are
 * scheduled after the render-state gets where the original makes them before; 2026-11-20: was a forced match, its
 * empty asm dropped by the owner's rule of 2026-11-19). The forced match's notes: the overlay globals are this
 * file's OWN, the identity matrix is two store chains kept above the render-state gets by an empty asm, the stash
 * fields are the pipeline call's, and the work sits in a do/while whose exit aligns the epilogue (the nop).
 * Draws the static overlay: stores its arguments (two 8-byte vectors, two ints and the float x 128.1 as an int)
 * where the pipeline's callbacks read them; with no pipeline returns 1; else rebuilds an identity matrix, sets the
 * render states (saving the old), runs the pipeline with the true tl clipper off, restores them and returns 0
 * (verified). */
#include "overlay.h"

/* overlay.h names them; the original reaches them gp-relative, so they are this file's own for the match build */
OWN(0x410090, RwV2d static_overlay_a);
OWN(0x410098, RwV2d static_overlay_b);
OWN(0x4100a0, int static_overlay_c);
OWN(0x4100a4, int static_overlay_alpha);
OWN(0x4100a8, int static_overlay_d);

int static_overlay_draw(RwV2d *a, RwV2d *b, int c, float alpha, int d)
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
    /* the original's epilogue label is 8-aligned (its loop exit): so is this one */
    do {
        static_overlay_matrix.right.x = static_overlay_matrix.up.y = static_overlay_matrix.at.z = 1.0f;
        static_overlay_matrix.pos.x = static_overlay_matrix.pos.y = static_overlay_matrix.pos.z =
            static_overlay_matrix.up.z = static_overlay_matrix.at.x = static_overlay_matrix.at.y =
            static_overlay_matrix.right.y = static_overlay_matrix.right.z = static_overlay_matrix.up.x = 0.0f;
        static_overlay_matrix.flags |= 0x20003;
        RwRenderStateGet(rwRENDERSTATEZTESTENABLE, &saved[0]);
        RwRenderStateGet(rwRENDERSTATEZWRITEENABLE, &saved[1]);
        RwRenderStateGet(rwRENDERSTATECULLMODE, &saved[2]);
        RwRenderStateGet(rwRENDERSTATESRCBLEND, &saved[3]);
        RwRenderStateGet(rwRENDERSTATEDESTBLEND, &saved[4]);
        RwRenderStateGet(rwRENDERSTATEVERTEXALPHAENABLE, &saved[5]);
        RwRenderStateGet(rwRENDERSTATETEXTUREFILTER, &saved[6]);
        RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 0);
        RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 0);
        RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDSRCALPHA);
        RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDINVSRCALPHA);
        RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 1);
        RwRenderStateSet(rwRENDERSTATETEXTUREFILTER, rwFILTERLINEAR);
        tl_clipper = rwsky_get_true_tl_clipper();
        stash = rw_im3d_get_stash();
        stash->matrix = &static_overlay_matrix;
        stash->vertices = 0;
        stash->unknown_0c = 0;
        stash->unknown_34 = 0;
        stash->pipeline = static_overlay_pipeline;
        stash->primitive = 6;
        stash->stride = 1;
        stash->count = 1;
        stash->count_38 = 1;
        stash->index_count = 1;
        rwsky_select_true_tl_clipper(0);
        RxPipelineExecute(static_overlay_pipeline, &stash->unknown_0c, 1);
        rwsky_select_true_tl_clipper(tl_clipper);
        RwRenderStateSet(rwRENDERSTATEZTESTENABLE, saved[0]);
        RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, saved[1]);
        RwRenderStateSet(rwRENDERSTATECULLMODE, saved[2]);
        RwRenderStateSet(rwRENDERSTATESRCBLEND, saved[3]);
        RwRenderStateSet(rwRENDERSTATEDESTBLEND, saved[4]);
        RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, saved[5]);
        RwRenderStateSet(rwRENDERSTATETEXTUREFILTER, saved[6]);
        return 0;
    } while (0);
    return 0;   /* unreachable: the loop exit label keeps the original's epilogue alignment */
}
