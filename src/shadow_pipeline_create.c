/* shadow_pipeline_create 0x155308: UNCHECKED (match_check.py: NO MATCH, 34 words differ, ours 154 words, original 154; same instructions, the register choice of the copy temporaries and the hoisted high parts differs).
 * Builds the projected shadows' RenderWare pipeline like particle_pipeline_create: creates and locks a pipeline,
 * adds the PS2 manager fragment, copies the library's uv, rgba and xyz (twice) clusters into this file's four,
 * sets each one's flags to (flags & ~0x2000) | 0xd, unlocks, hands them to the node as VU code arrays in slots 0,
 * 1, 3 and 5, sets the VU buffer sizes (4, 56, 18), then the node's private words (224, shadow_receivers_instance,
 * the table at 0x2db4c0) and stores the locked pipeline in shadow_pipeline. Returns 1 on success, 0 on failure
 * (verified words; roles inferred). */
#include "shadow.h"

int shadow_pipeline_create(void)
{
    void *locked = 0;
    void *pipeline;
    void *node;
    RxNodeDefinition *manager;

    pipeline = RxPipelineCreate();
    if (pipeline != 0) {
        locked = RxPipelineLock(pipeline);
        if (locked == 0)
            return 0;
        manager = RxNodeDefinitionGetPS2Manager(2);
        if (manager == 0)
            return 0;
        RxLockedPipeAddFragment(locked, 0, manager, 0);
        node = RxPipelineFindNodeByName(locked, manager->name, 0, 0);
        shadow_cluster_uv = rw_ps2_cluster_uv;
        shadow_cluster_rgba = rw_ps2_cluster_rgba;
        shadow_cluster_xyz = rw_ps2_cluster_xyz;
        shadow_cluster_xyz_b = rw_ps2_cluster_xyz;
        shadow_cluster_xyz.flags = (shadow_cluster_xyz.flags & ~0x2000) | 0xd;
        shadow_cluster_uv.flags = (shadow_cluster_uv.flags & ~0x2000) | 0xd;
        shadow_cluster_rgba.flags = (shadow_cluster_rgba.flags & ~0x2000) | 0xd;
        shadow_cluster_xyz_b.flags = (shadow_cluster_xyz_b.flags & ~0x2000) | 0xd;
        rwsky_ps2_manager_set_vu1_code_array(node, &shadow_cluster_xyz, 0);
        rwsky_ps2_manager_set_vu1_code_array(node, &shadow_cluster_uv, 1);
        rwsky_ps2_manager_set_vu1_code_array(node, &shadow_cluster_rgba, 3);
        rwsky_ps2_manager_set_vu1_code_array(node, &shadow_cluster_xyz_b, 5);
        RxPipelineNodePS2ManagerSetVUBufferSizes(node, 4, 56, 18);
        RxLockedPipeUnlock(locked);
        node = RxPipelineFindNodeByName(locked, manager->name, 0, 0);
        rwsky_ps2_manager_set_private_word0(node, 224);
        rw_sky2_pipeline_set_private_value_0x318(node, shadow_receivers_instance);
        rwsky_ps2_manager_set_private_word1(node, shadow_pipeline_table);
    }
    if (locked == 0)
        return 0;
    shadow_pipeline = locked;
    return 1;
}
