/* actor_start_clip: decomp-permuter's try (2026-11-15): 0 words differ from the original's, where src/actor_start_clip.c has 14.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void actor_start_clip(Actor *actor, int clip, int mode)
{
  unsigned int new_var;
  if (((unsigned int) (clip - 0x110)) <= (0x12c - 0x110))
  {
    mode |= 0x80;
  }
  anim_set_clip(actor->anim, clip, mode);
  new_var = mode & 0x2;
  if (new_var && (!(mode & 0x80)))
  {
    actor->flags |= 0x400000;
  }
}
