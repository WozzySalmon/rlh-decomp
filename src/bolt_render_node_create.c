/* bolt_render_node_create 0x1857d0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Builds the bolt pipeline's render node: creates and locks a pipeline, adds the allmat fragment, copies the library's five PS2 clusters (rgba, user1 to user4) into the bolt node's own definitions, sets their flag words (rgba and user1 get (rgba flags & ~0x2000) | 0xd; user2 to user4 get 0x6c00000d), generates them in material slots 3, 5, 6, 7, 8, sets the triangle VU buffer sizes (5, 12, 4), unlocks, finds the node again, sets its pipeline id 60, the VU code array (32) and the callbacks in slots 1 to 7 (verified words; roles inferred). Returns the pipeline, or 0 if it couldn't be created. */
#include "bolt.h"
#include "renderware.h"

void *bolt_render_node_create(void)
{
    void *pipeline;
    void *locked;
    void *node;
    RxNodeDefinition *definition;
    unsigned int flags;

    pipeline = RxPipelineCreate();
    if (pipeline != 0) {
        locked = RxPipelineLock(pipeline);
        definition = rw_ps2all_get_allmat_csl_name();
        RxLockedPipeAddFragment(locked, 0, definition, 0);
        node = RxPipelineFindNodeByName(locked, definition->name, 0, 0);
        bolt_cluster_rgba = rw_ps2_cluster_rgba;
        bolt_cluster_user1 = rw_ps2_cluster_user1;
        bolt_cluster_user2 = rw_ps2_cluster_user2;
        bolt_cluster_user3 = rw_ps2_cluster_user3;
        bolt_cluster_user4 = rw_ps2_cluster_user4;
        flags = (bolt_cluster_rgba.flags & ~0x2000) | 0xd;
        bolt_cluster_rgba.flags = flags;
        bolt_cluster_user2.flags = 0x6c00000d;
        bolt_cluster_user1.flags = flags;
        bolt_cluster_user3.flags = 0x6c00000d;
        bolt_cluster_user4.flags = 0x6c00000d;
        RxPipelineNodePS2AllMatGenerateCluster(node, &bolt_cluster_rgba, 3);
        RxPipelineNodePS2AllMatGenerateCluster(node, &bolt_cluster_user1, 5);
        RxPipelineNodePS2AllMatGenerateCluster(node, &bolt_cluster_user2, 6);
        RxPipelineNodePS2AllMatGenerateCluster(node, &bolt_cluster_user3, 7);
        RxPipelineNodePS2AllMatGenerateCluster(node, &bolt_cluster_user4, 8);
        rw_ps2all_mat_set_triangle_vu_buffer_sizes(node, 5, 12, 4);
        pipeline = RxLockedPipeUnlock(locked);
        node = RxPipelineFindNodeByName(pipeline, definition->name, 0, 0);
        rw_ps2all_mat_set_pipeline_id(node, 60);
        rw_ps2all_mat_set_vu_code_array(node, bolt_vu_code_array, 32);
        RxPipelineNodePS2AllMatSetCallBack(node, 1, rw_sky2_split_mesh_begin);
        RxPipelineNodePS2AllMatSetCallBack(node, 2, 0);
        RxPipelineNodePS2AllMatSetCallBack(node, 3, rw_sky2_alloc_pipeline_node_instance);
        RxPipelineNodePS2AllMatSetCallBack(node, 4, bolt_instance_setup);
        RxPipelineNodePS2AllMatSetCallBack(node, 5, bolt_node_render);
        RxPipelineNodePS2AllMatSetCallBack(node, 6, rw_sky2_split_mesh_next_chunk);
        RxPipelineNodePS2AllMatSetCallBack(node, 7, rw_sky2_node_callback_7);
    }
    return pipeline;
}
