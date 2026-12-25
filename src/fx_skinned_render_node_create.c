/* fx_skinned_render_node_create 0x1813e0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Builds the skinned effects pipeline's render node: creates a pipeline (its two flag words set to 278 and 1), locks it, adds the allmat fragment, generates the library's xyz, uv, rgba, normal and user1 clusters in material slots 0, 1, 3, 4, 5, sets the triangle VU buffer sizes (5, 44, 14), unlocks, finds the node again, sets its pipeline id 220, the VU code array (32) and the callbacks in slots 2 to 5. Returns the pipeline (verified from the words; roles inferred). */
#include "renderware.h"

void *fx_skinned_render_node_create(void)
{
    RxPipelineHeader *pipeline;
    void *locked;
    void *node;
    RxNodeDefinition *definition;

    pipeline = RxPipelineCreate();
    pipeline->plugin_id = 278;
    pipeline->plugin_data = 1;
    locked = RxPipelineLock(pipeline);
    definition = rw_ps2all_get_allmat_csl_name();
    locked = RxLockedPipeAddFragment(locked, 0, definition, 0);
    node = RxPipelineFindNodeByName(locked, definition->name, 0, 0);
    RxPipelineNodePS2AllMatGenerateCluster(node, &rw_ps2_cluster_xyz, 0);
    RxPipelineNodePS2AllMatGenerateCluster(node, &rw_ps2_cluster_uv, 1);
    RxPipelineNodePS2AllMatGenerateCluster(node, &rw_ps2_cluster_rgba, 3);
    RxPipelineNodePS2AllMatGenerateCluster(node, &rw_ps2_cluster_normal, 4);
    RxPipelineNodePS2AllMatGenerateCluster(node, &rw_ps2_cluster_user1, 5);
    rw_ps2all_mat_set_triangle_vu_buffer_sizes(node, 5, 44, 14);
    locked = RxLockedPipeUnlock(locked);
    node = RxPipelineFindNodeByName(locked, definition->name, 0, 0);
    rw_ps2all_mat_set_pipeline_id(node, 220);
    rw_ps2all_mat_set_vu_code_array(node, fx_skinned_vu_code_array, 32);
    RxPipelineNodePS2AllMatSetCallBack(node, 2, rw_sky2_node_callback_2);
    RxPipelineNodePS2AllMatSetCallBack(node, 3, rw_sky2_alloc_instance_data);
    RxPipelineNodePS2AllMatSetCallBack(node, 4, fx_pipeline_node_fill_vertices_and_weights);
    RxPipelineNodePS2AllMatSetCallBack(node, 5, fx_pipeline_node_render);
    return locked;
}
