/* npc_roll_idle_variant: decomp-permuter's try (2026-11-13): 13 words differ from the original's, where src/npc_roll_idle_variant.c has 35.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
int npc_roll_idle_variant(Actor *actor)
{
  NpcClipEntry *entry;
  NpcClipEntry **variant;
  if (!npc_clip_interruptible(actor))
  {
    return actor->anim->clip;
    variant = (NpcClipEntry **) ((((char *) actor) + 0x168) + 0x5c);
  }
  if (cinematic_mode_get())
  {
    return 1;
  }
  if (rand_int_range(0, 100) <= 80)
  {
    return 1;
  }
  asm("" : "+r"(variant));
  entry = npc_pick_idle_variant(actor, *((int *) (((char *) actor) + 0x24)), npc_clip_table, actor->anim->group);
  *variant = entry;
  if (!entry)
  {
    return 1;
  }
  return entry->clip;
}
