/* anim_root_sample: decomp-permuter's try (2026-11-15): 6 words differ from the original's, where src/anim_root_sample.c has 10.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void anim_root_sample(AnimState *anim)
{
  RwMatrix m;
  char *frame;
  RwV3d *new_var2;
  RwV3d *new_var;
  void *new_var3;
  new_var3 = anim->interp;
  if (anim->instance || new_var3)
  {
    void *hier = new_var3;
    if (anim->instance)
    {
      hier = anim_hierarchy(anim);
    }
    if (hier)
    {
      RpHAnimHierarchyUpdateMatrices(hier);
    }
  }
  frame = anim->root_frame;
  RwMatrixMultiply(&m, frame + 0x10, (*((char **) (frame + 4))) + 0x10);
  new_var = &m.pos;
  anim->root_pos.x = (*(&m.pos)).x;
  new_var2 = new_var;
  anim->root_pos.y = (*(&m.pos)).y;
  do
  {
    if (anim)
    {
      anim->root_pos.z = (*new_var2).z;
    }
    else
    {
      anim->root_pos.z = (*new_var).z;
    }
  }
  while (0);
}
