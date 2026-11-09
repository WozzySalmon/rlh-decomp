/* fx_static_pipeline_build 0x182d48: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Builds the growth effect's pipeline in two parts, ignoring its argument. First the render node: a pipeline with the allmat fragment, the library's xyz, uv, rgba and normal clusters in slots 0, 1, 3, 4, triangle VU buffer sizes (4, 55, 18), pipeline id 220, the VU code array (32) and callbacks in slots 2 to 5; it is kept in fx_static_render_pipeline (only if it unlocked). Then the instance node: a second pipeline with the PS2 "all" fragment, fx_static_node_instance in callback slot 1 and none in slot 2, and the render pipeline as its inner pipeline; kept in fx_static_built_pipeline and returned. Returns 0 if any step fails, destroying the pipeline it was building (verified from the words; roles inferred). It uses the node that rw_ps2all_mat_set_pipeline_id returns. */
#include "fx_static.h"

OWN(0x410084, void *fx_static_render_pipeline);   /* the growth effect's render-node pipeline, the inner pipeline of the finished one (verified use; role inferred) */

void *fx_static_pipeline_build(void *unused)
{
    void *pipeline;
    void *locked;
    void *locked2;
    void *node;
    RxNodeDefinition *definition;
    RxNodeDefinition *definition2;

    pipeline = RxPipelineCreate();
    if (pipeline == 0)
        return 0;
    locked = RxPipelineLock(pipeline);
    definition = rw_ps2all_get_allmat_csl_name();
    locked = RxLockedPipeAddFragment(locked, 0, definition, 0);
    node = RxPipelineFindNodeByName(locked, definition->name, 0, 0);
    RxPipelineNodePS2AllMatGenerateCluster(node, &rw_ps2_cluster_xyz, 0);
    RxPipelineNodePS2AllMatGenerateCluster(node, &rw_ps2_cluster_uv, 1);
    RxPipelineNodePS2AllMatGenerateCluster(node, &rw_ps2_cluster_rgba, 3);
    RxPipelineNodePS2AllMatGenerateCluster(node, &rw_ps2_cluster_normal, 4);
    rw_ps2all_mat_set_triangle_vu_buffer_sizes(node, 4, 55, 18);
    pipeline = RxLockedPipeUnlock(locked);
    if (pipeline != 0) {
        node = rw_ps2all_mat_set_pipeline_id(RxPipelineFindNodeByName(locked, definition->name, 0, 0), 220);
        rw_ps2all_mat_set_vu_code_array(node, fx_static_vu_code_array, 32);
        RxPipelineNodePS2AllMatSetCallBack(node, 2, 0);
        RxPipelineNodePS2AllMatSetCallBack(node, 3, rw_sky2_alloc_instance_data);
        RxPipelineNodePS2AllMatSetCallBack(node, 4, rw_sky2_fill_mesh_vertex_packets_dispatch);
        RxPipelineNodePS2AllMatSetCallBack(node, 5, fx_static_node_render);
        fx_static_render_pipeline = pipeline;
    }
    pipeline = RxPipelineCreate();
    if (pipeline != 0) {
        locked2 = RxPipelineLock(pipeline);
        if (locked2 != 0) {
            definition2 = RxNodeDefinitionGetPS2All();
            locked2 = RxLockedPipeAddFragment(locked2, 0, definition2, 0);
            pipeline = RxLockedPipeUnlock(locked2);
            if (pipeline != 0) {
                node = RxPipelineFindNodeByName(pipeline, definition2->name, 0, 0);
                RxPipelineNodePS2AllSetCallBack(node, 1, fx_static_node_instance);
                RxPipelineNodePS2AllSetCallBack(node, 2, 0);
                rwsky_ps2_all_set_inner_pipeline(node, fx_static_render_pipeline);
                fx_static_built_pipeline = pipeline;
                return pipeline;
            }
            RxPipelineDestroy(locked2);
            return 0;
        }
        RxPipelineDestroy(pipeline);
    }
    return 0;
}
