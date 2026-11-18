/* shadow_blend_projected 0x155570: byte for byte the original's (match_check.py: MATCH, 2026-11-16, the matrix as
 * one 1.0f chain and three 0.0f chains (one shared constant register), stash->vertices before the
 * stride/unknown/pipeline/primitive stores with the three (unsigned short)shadow_projected_count * 3 fields last,
 * an empty do-while for the original's 8-align nop at +0x15c, and a float pin-free block whose first count product
 * and shadow_triangles address keep the original's a3/v0).
 * When shadows were gathered (shadow_projected_count), rebuilds the identity
 * matrix, fills the pipeline stash (3 positions per triangle, 12 bytes each, from the gathered triangles) and
 * draws them blended through the shadow pipeline. */
#include "shadow.h"

void shadow_blend_projected(void)
{
    PipelineStash *stash;

    if (shadow_projected_count == 0)
        return;
    shadow_blend_matrix.right.x = shadow_blend_matrix.up.y = shadow_blend_matrix.at.z = 1.0f;
    shadow_blend_matrix.flags |= 0x20003;
    shadow_blend_matrix.right.y = shadow_blend_matrix.right.z = shadow_blend_matrix.up.x = 0.0f;
    shadow_blend_matrix.up.z = shadow_blend_matrix.at.x = shadow_blend_matrix.at.y = 0.0f;
    shadow_blend_matrix.pos.x = shadow_blend_matrix.pos.y = shadow_blend_matrix.pos.z = 0.0f;
    do { } while (0);   /* nudge: an empty do-while 8-aligns the next label, the original's nop at +0x15c */
    stash = rw_im3d_get_stash();
    stash->matrix = &shadow_blend_matrix;
    stash->vertices = shadow_triangles;
    stash->stride = 12;
    stash->unknown_0c = 0;
    stash->unknown_34 = 0;
    stash->pipeline = shadow_pipeline;
    stash->primitive = 3;
    stash->count = (unsigned short)shadow_projected_count * 3;
    stash->count_38 = (unsigned short)shadow_projected_count * 3;
    stash->index_count = (unsigned short)shadow_projected_count * 3;
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 1);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 0);
    RwRenderStateSet(rwRENDERSTATETEXTUREADDRESS, rwTEXTUREADDRESSCLAMP);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 1);
    RwRenderStateSet(rwRENDERSTATETEXTUREFILTER, rwFILTERLINEAR);
    RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDZERO);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDINVSRCALPHA);
    RxPipelineExecute(shadow_pipeline, &stash->unknown_0c, 1);
}
