/* player_start_clip_unless_playing: decomp-permuter's try (2026-11-16): 2 words differ from the original's, where src/player_start_clip_unless_playing.c has 22.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void player_start_clip_unless_playing(Player *p, int clip, int mode)
{
  int new_var;
  AnimState *anim = p->actor.anim;
  int playing;
  if (((unsigned int) (clip - 0x110)) < 0x1d)
  {
    new_var = anim->upper_clip;
    playing = (new_var == clip) ? (anim->upper_playing) : (0);
  }
  else
  {
    new_var = anim->clip;
    playing = (new_var == clip) ? (anim->playing) : (0);
  }
  if (!((new_var == clip) ? (anim->playing) : (0)))
  {
    actor_start_clip(&p->actor, clip, mode);
  }
  return 0;
}
