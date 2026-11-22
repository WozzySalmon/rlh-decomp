/* fx_quads_update: decomp-permuter's try (2026-11-22): 164 words differ from the original's, where src/fx_quads_update.c has 194.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void fx_quads_update(void)
{
  int i;
  int j;
  int index;
  SmokeStreak *marker;
  SmokeStreak *streak;
  SmokeStreakVertex *vertex;
  unsigned char *c;
  Actor *actor;
  RwV3d *position;
  RwV3d centre;
  RwV3d corner0;
  RwV3d corner1;
  RwV3d corner2;
  RwV3d corner3;
  RwV3d tmp;
  float sine;
  float cosine;
  float *cos_base;
  SmokeStreak *base;
  base = smoke_streaks;
  cos_base = cos_table;
  for (i = 0; i < 16; i++)
  {
    marker = &base[i];
    if (!marker->active)
    {
      continue;
    }
    actor = marker->target;
    if (!actor)
    {
      marker->active = 0;
      continue;
    }
    if (((*((unsigned long long *) (&actor->flags))) & 0x8001000009ULL) != 0x8000000000ULL)
    {
      marker->active = 0;
      continue;
    }
    position = &actor->pos;
    if (actor->attach)
    {
      position = actor_target_position(actor->attach);
    }
    centre.x = position->x;
    centre.y = position->y;
    centre.z = position->z;
    if (marker->target && (((Actor *) marker->target)->flags & 0x40000))
    {
      centre.y = centre.y - 0.1f;
    }
    else
    {
      centre.y = centre.y + 0.1f;
    }
    marker->angle = marker->angle + (marker->turn * 0.033333335f);
    if (marker->angle < 0.0f)
    {
      marker->angle = marker->angle + 360.0f;
    }
    else
      if (marker->angle > 360.0f)
    {
      marker->angle = marker->angle - 360.0f;
    }
    index = ((int) ((marker->angle * 2048.0f) / 360.0f)) & 0x7ff;
    sine = marker->radius * sin_table[index];
    cosine = marker->radius * cos_base[index];
    corner0.x = (-cosine) + centre.x;
    corner0.y = centre.y;
    corner0.z = sine + centre.z;
    corner1.x = (-sine) + centre.x;
    corner1.y = centre.y;
    corner1.z = (-cosine) + centre.z;
    corner2.x = sine + centre.x;
    corner2.y = centre.y;
    corner2.z = cosine + centre.z;
    corner3.x = cosine + centre.x;
    corner3.y = centre.y;
    corner3.z = (-sine) + centre.z;
    vertex = marker->quad->vertices;
    tmp.x = corner2.x;
    tmp.y = corner2.y;
    tmp.z = corner2.z;
    (vertex++)->position = tmp;
    tmp.x = corner3.x;
    tmp.y = corner3.y;
    tmp.z = corner3.z;
    (vertex++)->position = tmp;
    tmp.x = corner1.x;
    tmp.y = corner1.y;
    tmp.z = corner1.z;
    (vertex++)->position = tmp;
    tmp.x = corner2.x;
    tmp.y = corner2.y;
    tmp.z = corner2.z;
    (vertex++)->position = tmp;
    tmp.x = corner1.x;
    tmp.y = corner1.y;
    tmp.z = corner1.z;
    (vertex++)->position = tmp;
    tmp.x = corner0.x;
    tmp.y = corner0.y;
    tmp.z = corner0.z;
    vertex->position = tmp;
    ((Actor *) marker->target)->flags2 &= ~0x80;
    marker->life = 10;
    marker->delay = 0;
  }

  for (i = 16; i < 96; i++)
  {
    streak = &smoke_streaks[i];
    if (streak->active)
    {
      if (streak->delay > 0)
      {
        streak->delay--;
      }
      else
      {
        streak->life--;
        if (streak->life > 0)
        {
          streak->alpha = streak->alpha + streak->alpha_rate;
          if (streak->alpha < 0.0f)
          {
            streak->life = 0;
          }
          else
          {
            streak->colour[3] = (int) streak->alpha;
            for (j = 0; j < 6; j++)
            {
              vertex = &streak->quad->vertices[j];
              vertex->position.x += ((float *) streak->velocity)[j * 4];
              vertex->position.y += ((float *) streak->velocity)[(j * 4) + 1];
              vertex->position.z += ((float *) streak->velocity)[(j * 4) + 2];
 do { c = vertex->colour; vertex->colour[0] = streak->colour[2]; c[1] = streak->colour[1]; c[2] = streak->colour[0]; c[3] = streak->colour[3]; } while (0);
            }

          }
        }
        else
        {
          streak->active = 0;
        }
      }
    }
  }

}
