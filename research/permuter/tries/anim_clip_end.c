/* anim_clip_end: decomp-permuter's try (2026-11-22): 2 words differ from the original's, where src/anim_clip_end.c has 3.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void *anim_clip_end(void *interp_arg, AnimState *anim)
{
  Hierarchy *interp = interp_arg;
  RwV3d *root;
  unsigned int loop;
  float t;
  if (!anim)
  {
    return interp;
  }
  interp++;
  interp--;
  anim_hierarchy_record_find(interp_arg);
  anim->mode |= 0x200;
  if (anim->mode & 0x002)
  {
    anim->playing = 0;
    return interp;
  }
  loop = anim->record->loop_frame;
  anim->frame = loop;
  if (loop)
  {
    t = ((float) (loop - 1)) * (1.0f / 30.0f);
    if (interp->anim->duration < t)
    {
      t = 0.0f;
    }
    RtAnimInterpolatorSetCurrentTime(interp, t);
    {
      int root_frame;
      root_frame = anim->root_frame;
      if (root_frame)
      {
        anim_root_sample(anim);
        RtAnimInterpolatorAddAnimTime(interp, anim->rate * (1.0f / 30.0f));
      }
    }
  }
  else
    if (anim->root_frame)
  {
    root = &anim->root_pos;
    root->x = root->x - root->x;
    root->y = root->y - root->y;
    root->z = root->z - root->z;
  }
  return interp;
}
