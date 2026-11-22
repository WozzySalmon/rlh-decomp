/* anim_lip_sync: decomp-permuter's try (2026-11-22): 15 words differ from the original's, where src/anim_lip_sync.c has 32.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void anim_lip_sync(AnimState *anim, LipSync *lip)
{
  unsigned int step;
  unsigned int cur;
  unsigned int hi;
  unsigned int nib;
  unsigned int level;
  void *hier;
  HierarchyRecord *rec;
  float angle;
  RwV3d axis;
  int node;
  if (((!(lip->step < lip->length)) || (!voice_over_is_playing(lip->handle))) || (!lip->levels))
  {
    lip->levels = 0;
    return;
  }
  if (lip->step == 0)
  {
    if (!sound_lip_finished(lip->handle))
    {
      return;
    }
    sound_lip_frame(lip->handle);
  }
  step = lip->step;
  cur = step;
  lip->step = cur + 1;
  level = lip->levels[cur >> 2];
  if (cur & 2)
  {
    nib = level & 0xf;
  }
  else
  {
    hi = level >> 4;
    nib = hi & 0xf;
  }
  level = (char) nib;
  if (step & 1)
  {
    cur = cur + 1;
    hi = nib + level_at(lip->levels, cur);
    level = hi >> 1;
  }
  anim_bind_instance = anim->instance;
  hier = anim_hierarchy(anim);
  if (!hier)
  {
    return;
  }
  rec = anim_hierarchy_record_find(hier);
  if (rec->upper && anim->upper_playing)
  {
    hier = rec->upper;
  }
  if (anim->group == 0x12)
  {
    float quat[4];
    int node2;
    node = rw_hanim_id_to_index(hier, 3003);
    node2 = rw_hanim_id_to_index(hier, 3004);
    if ((node == (-1)) || (node2 == (-1)))
    {
      return;
    }
    hi = level & 0xf;
    angle = (float) ((int) hi);
    angle /= 15.0f;
    angle *= 40.0f;
    angle *= lip->scale;
    axis = (RwV3d){1.0f, 0.0f, 0.0f};
    anim_key_quat_read(quat, hier, node);
    RtQuatRotate(quat, (float *) (&axis), -angle, 2);
    anim_key_quat_write(quat, hier, node);
    anim_key_quat_read(quat, hier, node2);
    RtQuatRotate(quat, (float *) (&axis), angle, 2);
    anim_key_quat_write(quat, hier, node2);
  }
  else
  {
    float quat[4];
    node = rw_hanim_id_to_index(hier, 3000);
    if (node == (-1))
    {
      return;
    }
    hi = level & 0xf;
    angle = ((((float) ((int) hi)) / 15.0f) * 20.0f) * lip->scale;
    axis = (RwV3d){0.0f, 0.0f, 1.0f};
    if (anim->group == 0x53)
    {
      axis.x = 1.0f;
      axis.z = 0.0f;
    }
    anim_key_quat_read(quat, hier, node);
    RtQuatRotate(quat, (float *) (&axis), angle, 2);
    anim_key_quat_write(quat, hier, node);
  }
  RpHAnimHierarchyUpdateMatrices(hier);
}
