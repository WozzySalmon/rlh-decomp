/* anim_attach_skin_to_hierarchy: decomp-permuter's try (2026-11-22): 7 words differ from the original's, where src/anim_attach_skin_to_hierarchy.c has 36.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void anim_attach_skin_to_hierarchy(void *atomic, Hierarchy *hierarchy, void *frame, int from_atomic)
{
  HierarchyRecord *rec = anim_hierarchy_record_find(0);
  unsigned int flags;
  if (from_atomic)
  {
    hierarchy = RpSkinAtomicGetHAnimHierarchy(atomic);
  }
  if (hierarchy)
  {
    flags = hierarchy->flags | 0x1000;
 do { hierarchy->flags = flags; rw_hanim_hierarchy_bind_frames(hierarchy); rec->base = hierarchy; rec->fade = RpHAnimHierarchyCreateFromHierarchy(hierarchy, flags, 0x24); rec->live = RpHAnimHierarchyCreateFromHierarchy(hierarchy, flags, 0x24); RpHAnimFrameSetHierarchy(frame, rec->live); rw_hanim_hierarchy_bind_frames(rec->live); RpHAnimFrameSetHierarchy(frame, hierarchy); rec->live->frame = hierarchy->frame; } while (0);
  }
  rec->upper = 0;
}
