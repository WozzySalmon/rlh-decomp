/* anim_root_sample: decomp-permuter's try (2026-11-13): 9 words differ from the original's, where src/anim_root_sample.c has 10.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void anim_root_sample(AnimState *anim)
{
  RwMatrix m;
  char *frame;
  if (anim->instance || anim->interp)
  {
    void *hier = anim->interp;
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
  anim->root_pos.x = m.pos.x;
  anim->root_pos.y = m.pos.y;
 do { anim->root_pos.z = m.pos.z; } while (0);
}
