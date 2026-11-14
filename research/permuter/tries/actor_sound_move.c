/* actor_sound_move: decomp-permuter's try (2026-11-13): 6 words differ from the original's, where src/actor_sound_move.c has 7.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void actor_sound_move(int handle, RwV3d *to)
{
  SoundTrack *track;
  int i;
  RwV3d *pos;
  if ((handle == 0) || (to == 0))
  {
    return;
  }
  i = 0;
  track = sound_tracks;
  goto test;
  next:
  asm volatile("");

  track++;
  i++;
  test:
  if (i >= sound_track_count)
  {
    return;
  }

  i = track->sound;
  if (i != handle)
  {
    goto next;
  }
  sound_move_actor_voices(track->sound, to);
  pos = &track->pos;
  pos->x = to->x;
  pos->y = to->y;
  pos->z = to->z;
}
