/* particle_pipeline_create: the least of decomp-permuter's try that matches the original word for word (minimise.py), where src/particle_pipeline_create.c had 14 words differing.
 * Not a file for src/: the permuter's formatting, macros expanded, no comments. The change it shows is made in the src file
 * by hand (research/permuter/README.md). */
int particle_pipeline_create(void)
{
  void *locked = 0;
  RxNodeDefinition *manager;
  void *node;
  void *pipeline;
  pipeline = RxPipelineCreate();
  if (pipeline != 0)
  {
    locked = RxPipelineLock(pipeline);
    if (locked == 0)
    {
      return 1;
    }
    manager = RxNodeDefinitionGetPS2Manager(2);
    if (manager == 0)
    {
      return 1;
    }
    RxLockedPipeAddFragment(locked, 0, manager, 0);
    node = RxPipelineFindNodeByName(locked, manager->name, 0, 0);
    particle_cluster_user3.flags = 0x6c00000d;
    particle_cluster_user3 = rw_ps2_cluster_user3;
    particle_cluster_user4 = rw_ps2_cluster_user4;
    particle_cluster_user3.flags = 0x6c00000d;
    particle_cluster_user4.flags = 0x6c00000d;
    particle_cluster_user1 = rw_ps2_cluster_user1;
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
  {
    return 1;
  }
  particle_pipeline = locked;
  return 0;
}
