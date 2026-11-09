/* static_pipeline_build 0x183688: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Builds the static overlay's render node: creates and locks a pipeline, adds the allmat fragment, copies the library's user1 cluster into static_cluster_user1 with flags 0x6c00000d and generates it in slot 5, sets the triangle VU buffer sizes (1, 12, 4), unlocks, finds the node again, sets pipeline id 12, the VU code array (32) and the callbacks in slots 1 to 7. Returns the pipeline, or 0 when it could not be created (verified from the words; roles inferred). */
#include "overlay.h"

void *static_pipeline_build(void)
{
    void *pipeline;
    void *locked;
    void *node;
    RxNodeDefinition *definition;

    pipeline = RxPipelineCreate();
    if (pipeline != 0) {
        locked = RxPipelineLock(pipeline);
        definition = rw_ps2all_get_allmat_csl_name();
        RxLockedPipeAddFragment(locked, 0, definition, 0);
        node = RxPipelineFindNodeByName(locked, definition->name, 0, 0);
        static_cluster_user1 = rw_ps2_cluster_user1;
        static_cluster_user1.flags = 0x6c00000d;
        RxPipelineNodePS2AllMatGenerateCluster(node, &static_cluster_user1, 5);
        rw_ps2all_mat_set_triangle_vu_buffer_sizes(node, 1, 12, 4);
        pipeline = RxLockedPipeUnlock(locked);
        node = RxPipelineFindNodeByName(pipeline, definition->name, 0, 0);
        rw_ps2all_mat_set_pipeline_id(node, 12);
        rw_ps2all_mat_set_vu_code_array(node, static_vu_code_array, 32);
        RxPipelineNodePS2AllMatSetCallBack(node, 1, rw_sky2_split_mesh_begin);
        RxPipelineNodePS2AllMatSetCallBack(node, 2, 0);
        RxPipelineNodePS2AllMatSetCallBack(node, 3, rw_sky2_alloc_pipeline_node_instance);
        RxPipelineNodePS2AllMatSetCallBack(node, 4, static_node_instance);
        RxPipelineNodePS2AllMatSetCallBack(node, 5, static_bridge);
        RxPipelineNodePS2AllMatSetCallBack(node, 6, rw_sky2_split_mesh_next_chunk);
        RxPipelineNodePS2AllMatSetCallBack(node, 7, rw_sky2_node_callback_7);
    }
    return pipeline;
}
