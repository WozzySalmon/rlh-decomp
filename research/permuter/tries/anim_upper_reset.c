/* anim_upper_reset: decomp-permuter's try (2026-11-13): 39 words differ from the original's, where src/anim_upper_reset.c has 44.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void anim_upper_reset(AnimState *anim)
{
  Hierarchy *h = anim->interp;
  HierarchyRecord *rec;
  if (anim->instance)
  {
    h = anim_hierarchy(anim);
  }
  if (!h)
  {
    return;
  }
 do { rec = anim_hierarchy_record_find(h); if (anim->mode & 0x020) { return; } anim_attach_upper_hierarchy(anim, rec->base); anim_upper_link(rec, rec->base); } while (0);
}
