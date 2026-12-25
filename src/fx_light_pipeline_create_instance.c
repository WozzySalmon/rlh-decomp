/* fx_light_pipeline_create_instance 0x189988: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Builds the lit-geometry render pipeline: a pipeline (its header's plugin_id set to 1 before locking), locked, with the allmat fragment, the library's xyz, uv, rgba and normal clusters in slots 0, 1, 3, 4, triangle VU buffer sizes (4, 69, 23), unlocked; then pipeline id 276 and material callbacks in slots 1 and 3 to 8. Returns the pipeline, or 0 after destroying it when locking or unlocking failed (verified from the words; roles inferred). */
#include "fx_light.h"

void *fx_light_pipeline_create_instance(void)
{
    void *pipeline;
    void *locked;
    void *node;
    RxNodeDefinition *definition;

    pipeline = RxPipelineCreate();
    if (pipeline != 0) {
        ((RxPipelineHeader *)pipeline)->plugin_id = 1;
        locked = RxPipelineLock(pipeline);
        if (locked != 0) {
            definition = rw_ps2all_get_allmat_csl_name();
            locked = RxLockedPipeAddFragment(locked, 0, definition, 0);
            node = RxPipelineFindNodeByName(locked, definition->name, 0, 0);
            RxPipelineNodePS2AllMatGenerateCluster(node, &rw_ps2_cluster_xyz, 0);
            RxPipelineNodePS2AllMatGenerateCluster(node, &rw_ps2_cluster_uv, 1);
            RxPipelineNodePS2AllMatGenerateCluster(node, &rw_ps2_cluster_rgba, 3);
            RxPipelineNodePS2AllMatGenerateCluster(node, &rw_ps2_cluster_normal, 4);
            rw_ps2all_mat_set_triangle_vu_buffer_sizes(node, 4, 69, 23);
            locked = RxLockedPipeUnlock(locked);
            if (locked != 0) {
                node = RxPipelineFindNodeByName(locked, definition->name, 0, 0);
                rw_ps2all_mat_set_pipeline_id(node, 276);
                RxPipelineNodePS2AllMatSetCallBack(node, 1, rw_sky2_split_mesh_begin);
                RxPipelineNodePS2AllMatSetCallBack(node, 3, rw_sky2_alloc_pipeline_node_instance);
                RxPipelineNodePS2AllMatSetCallBack(node, 4, rwsky_light_pipeline_build_packet);
                RxPipelineNodePS2AllMatSetCallBack(node, 5, rw_sky2_emit_gs_state_packet);
                RxPipelineNodePS2AllMatSetCallBack(node, 6, rw_sky2_split_mesh_next_chunk);
                RxPipelineNodePS2AllMatSetCallBack(node, 7, rw_sky2_node_callback_7);
                RxPipelineNodePS2AllMatSetCallBack(node, 8, rw_sky2_node_callback_8);
                return pipeline;
            }
        }
        RxPipelineDestroy(pipeline);
    }
    return 0;
}
