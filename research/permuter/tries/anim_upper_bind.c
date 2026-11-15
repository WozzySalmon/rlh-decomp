/* anim_upper_bind: decomp-permuter's try (2026-11-15): 27 words differ from the original's, where src/anim_upper_bind.c has 46.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void anim_upper_bind(AnimState *anim)
{
  void *instance = anim->instance;
  Hierarchy *h = anim->interp;
  HierarchyRecord *rec;
  void *clip;
  if ((!instance) && (!h))
  {
    return;
  }
  anim->upper_playing = 0;
  clip = anim_clip_find(anim->group, anim->upper_clip, (ClipRecord **) (&anim->upper_record));
  if (!clip)
  {
    return;
  }
  if (instance)
  {
    h = anim_hierarchy(anim);
  }
 do { if (!h) { return; } rec = anim_hierarchy_record_find(h); } while (0);
  if (anim->upper_mode & 0x010)
  {
    rw_interp_set_anim(rec->upper, clip);
  }
  anim_attach_upper_hierarchy(anim, rec->live);
  rw_interp_set_anim(rec->live, clip);
  anim_upper_link(rec, rec->live);
  anim->upper_playing = 1;
}
