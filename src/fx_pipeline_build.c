/* fx_pipeline_build 0x1801a0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Builds the effects pipeline in two parts, ignoring its argument. First the material node: a pipeline with the allmat fragment, the library's xyz, uv, rgba and normal clusters in slots 0, 1, 3, 4, triangle VU buffer sizes (4, 69, 23), pipeline id 276, the VU code array (32) and callbacks in slots 2 to 5; kept in fx_material_node_pipeline (only if it unlocked). Then the outer node: a second pipeline with the PS2 "all" fragment, fx_instance_setup in callback slot 1 and none in slot 2, and the material pipeline as its inner pipeline; kept in fx_built_pipeline and returned. Returns 0 if a step fails (verified from the words; roles inferred). Twin of fx_static_pipeline_build. */
#include "renderware.h"
#include "model_instance.h"

OWN(0x41005c, void *fx_material_node_pipeline);

void *fx_pipeline_build(void *unused)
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
    rw_ps2all_mat_set_triangle_vu_buffer_sizes(node, 4, 69, 23);
    pipeline = RxLockedPipeUnlock(locked);
    if (pipeline != 0) {
        node = rw_ps2all_mat_set_pipeline_id(RxPipelineFindNodeByName(locked, definition->name, 0, 0), 276);
        rw_ps2all_mat_set_vu_code_array(node, fx_vu_code_array, 32);
        RxPipelineNodePS2AllMatSetCallBack(node, 2, 0);
        RxPipelineNodePS2AllMatSetCallBack(node, 3, rw_sky2_alloc_instance_data);
        RxPipelineNodePS2AllMatSetCallBack(node, 4, rw_sky2_fill_mesh_vertex_packets_dispatch);
        RxPipelineNodePS2AllMatSetCallBack(node, 5, fx_mat_bridge);
        fx_material_node_pipeline = pipeline;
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
                RxPipelineNodePS2AllSetCallBack(node, 1, fx_instance_setup);
                RxPipelineNodePS2AllSetCallBack(node, 2, 0);
                rwsky_ps2_all_set_inner_pipeline(node, fx_material_node_pipeline);
                fx_built_pipeline = pipeline;
                return pipeline;
            }
            RxPipelineDestroy(locked2);
            return 0;
        }
        RxPipelineDestroy(pipeline);
    }
    return 0;
}
