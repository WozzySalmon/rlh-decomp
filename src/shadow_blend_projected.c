/* shadow_blend_projected 0x155570: when shadows were gathered (shadow_projected_count), rebuilds the identity
 * matrix, fills the pipeline stash (3 positions per triangle, 12 bytes each, from the gathered triangles) and
 * draws them blended through the shadow pipeline. */
#include "shadow.h"

void shadow_blend_projected(void)
{
    PipelineStash *stash;
    unsigned int count;

    if (shadow_projected_count == 0)
        return;
    shadow_blend_matrix.right.x = 1.0f;
    shadow_blend_matrix.pos.z = 0.0f;
    shadow_blend_matrix.flags |= 0x20003;
    shadow_blend_matrix.at.z = 1.0f;
    shadow_blend_matrix.up.y = 1.0f;
    shadow_blend_matrix.up.x = 0.0f;
    shadow_blend_matrix.right.z = 0.0f;
    shadow_blend_matrix.right.y = 0.0f;
    shadow_blend_matrix.up.z = 0.0f;
    shadow_blend_matrix.at.x = 0.0f;
    shadow_blend_matrix.at.y = 0.0f;
    shadow_blend_matrix.pos.y = 0.0f;
    shadow_blend_matrix.pos.x = 0.0f;
    stash = rw_im3d_get_stash();
    count = shadow_projected_count & 0xffff;
    stash->matrix = &shadow_blend_matrix;
    stash->stride = 12;
    stash->unknown_0c = 0;
    stash->unknown_34 = 0;
    stash->vertices = shadow_triangles;
    stash->pipeline = shadow_pipeline;
    stash->primitive = 3;
    stash->count = count * 3;
    stash->count_38 = count * 3;
    stash->index_count = count * 3;
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 1);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 0);
    RwRenderStateSet(rwRENDERSTATETEXTUREADDRESS, rwTEXTUREADDRESSCLAMP);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 1);
    RwRenderStateSet(rwRENDERSTATETEXTUREFILTER, rwFILTERLINEAR);
    RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDZERO);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDINVSRCALPHA);
    RxPipelineExecute(shadow_pipeline, &stash->unknown_0c, 1);
}
