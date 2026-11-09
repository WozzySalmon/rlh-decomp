/* world_matpipe_build 0x1526f0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Builds the world's material-stage pipeline: creates and locks a pipeline, adds the allmat fragment, generates the
 * library's xyz, uv, rgba and normal clusters in material slots 0, 1, 3 and 4, sets the triangle VU buffer sizes
 * (4, 69, 23), unlocks, finds the node again, sets its pipeline id 276 (0x114), the VU code array (32) and the
 * callbacks in slots 2 to 5 (verified words; roles inferred). Returns the pipeline, or 0 if it couldn't be built
 * (a failed lock destroys it). */
#include "world.h"
#include "renderware.h"

void *world_matpipe_build(void)
{
    void *pipeline;
    void *locked;
    void *node;
    RxNodeDefinition *definition;

    pipeline = RxPipelineCreate();
    if (pipeline != 0) {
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
                node = ((void *(*)(void *, int))rw_ps2all_mat_set_pipeline_id)(
                    RxPipelineFindNodeByName(locked, definition->name, 0, 0), 276);
                rw_ps2all_mat_set_vu_code_array(node, world_vu_code_array, 32);
                RxPipelineNodePS2AllMatSetCallBack(node, 2, rw_sky2_node_callback_2);
                RxPipelineNodePS2AllMatSetCallBack(node, 3, rw_sky2_alloc_instance_data);
                RxPipelineNodePS2AllMatSetCallBack(node, 4, rw_sky2_fill_mesh_vertex_packets_dispatch);
                RxPipelineNodePS2AllMatSetCallBack(node, 5, world_material_bridge);
                return pipeline;
            }
        }
        RxPipelineDestroy(pipeline);
    }
    return 0;
}
