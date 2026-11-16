/* particle_pipeline_create 0x152cf8: byte for byte the original's (match_check.py: MATCH, 2026-11-10, since the
 * change decomp-permuter found (its comment in the code)).
 * Builds the particles' RenderWare pipeline: creates and locks a pipeline, adds the PS2 manager fragment, copies the
 * library's user clusters into this file's four (user3 and user4 get flags 0x6c00000d), unlocks, hands the clusters
 * to the node as VU code arrays in slots 5 to 8, sets the VU buffer sizes (4, 32, 10), then the node's private words
 * (128, particle_upload, 0x2ced40). Stores the locked pipeline in particle_pipeline. Returns 0 on success, 1 on
 * failure (verified words; roles inferred). */
#include "effect.h"

int particle_pipeline_create(void)
{
    void *locked = 0;
    RxNodeDefinition *manager;
    void *node;
    void *pipeline;

    pipeline = RxPipelineCreate();
    if (pipeline != 0) {
        locked = RxPipelineLock(pipeline);
        if (locked == 0)
            return 1;
        manager = RxNodeDefinitionGetPS2Manager(2);
        if (manager == 0)
            return 1;
        RxLockedPipeAddFragment(locked, 0, manager, 0);
        node = RxPipelineFindNodeByName(locked, manager->name, 0, 0);
        particle_cluster_user3.flags = 0x6c00000d;
        particle_cluster_user3 = rw_ps2_cluster_user3;
        particle_cluster_user4 = rw_ps2_cluster_user4;
        particle_cluster_user3.flags = 0x6c00000d;
        particle_cluster_user4.flags = 0x6c00000d;
        particle_cluster_user1 = rw_ps2_cluster_user1;   /* before user2's: the order the original's temporaries need
                                                            (decomp-permuter, 2026-11-10) */
        particle_cluster_user2 = rw_ps2_cluster_user2;
        rwsky_ps2_manager_set_vu1_code_array(node, &particle_cluster_user1, 5);
        rwsky_ps2_manager_set_vu1_code_array(node, &particle_cluster_user2, 6);
        rwsky_ps2_manager_set_vu1_code_array(node, &particle_cluster_user3, 7);
        rwsky_ps2_manager_set_vu1_code_array(node, &particle_cluster_user4, 8);
        RxPipelineNodePS2ManagerSetVUBufferSizes(node, 4, 32, 10);
        RxLockedPipeUnlock(locked);
        node = RxPipelineFindNodeByName(locked, manager->name, 0, 0);
        rwsky_ps2_manager_set_private_word0(node, 128);
        rw_sky2_pipeline_set_private_value_0x318(node, particle_upload);
        rwsky_ps2_manager_set_private_word1(node, particle_private_table);
    }
    if (locked == 0)
        return 1;
    particle_pipeline = locked;
    return 0;
}
