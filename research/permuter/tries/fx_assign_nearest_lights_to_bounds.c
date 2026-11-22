/* fx_assign_nearest_lights_to_bounds: decomp-permuter's try (2026-11-22): 55 words differ from the original's, where src/fx_assign_nearest_lights_to_bounds.c has 60.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void fx_assign_nearest_lights_to_bounds(RpWorld *world)
{
  RwBBox *box = &world->bounding_box;
  float radius;
  RwV3d centre;
  RwV3d reach;
  LitNear near[4];
  ActorQuery query;
  LitScratch scratch;
  LitSkip *skip;
  LightData *data;
  LightSlot *slot;
  RwV3d *mid;
  RwV3d *from;
  void **light;
  RwObject *obj;
  Actor *cand;
  float score;
  float dx;
  float dy;
  float dz;
  int i;
  int next;
  float supx;
  float supy;
  float supz;
  int j;
  int clear_n;
  short lit;
  int on;
  int near_off;
  Actor **nearp;
  {
    float infx;
    float infy;
    float infz;
    float sx;
    float sy;
    float sz;
    supx = box->sup.x;
    infx = box->inf.x;
    supy = box->sup.y;
    infy = box->inf.y;
    supz = box->sup.z;
    infz = box->inf.z;
 do { sx = supx + infx; sy = supy + infy; sz = supz + infz; centre.x = sx * 0.5f; centre.y = sy * 0.5f; centre.z = sz * 0.5f; } while (0);
  }
  reach.x = supx - centre.x;
  {
    float ry = supy - centre.y;
    reach.y = ry;
  }
  reach.z = supz - centre.z;
  radius = RwV3dLength(&reach);
  clear_n = 3;
  {
    char *sp;
    char *lp;
    sp = (char *) (&near[0].score);
    lp = (char *) (&near[0].light);
    for (; clear_n >= 0; clear_n--)
    {
      *((Actor **) lp) = 0;
      lp += sizeof(LitNear);
      *((float *) sp) = 0.0f;
      sp += sizeof(LitNear);
    }

  }
  actor_query_init_ret(&query, 0, &centre, radius, 0.0f);
  actor_query_set_kind(&query, 0x11);
  while ((cand = actor_query_iterate(&query)) != 0)
  {
    data = (LightData *) (((char *) cand) + 0x168);
    skip = (LitSkip *) (((char *) data) + ((int) (&((LightData *) 0)->exclude_kinds[0])));
    mid = &centre;
    from = (cand->attach) ? (actor_target_position(cand->attach)) : (&cand->pos);
    on = data->on;
    dx = mid->x - from->x;
    dy = mid->y - from->y;
    dz = mid->z - from->z;
    score = ((dx * dx) + (dy * dy)) + (dz * dz);
    scratch.offset.x = dx;
    scratch.offset.y = dy;
    scratch.offset.z = dz;
    if (on == 0)
    {
      continue;
    }
    lit = !(data->flags & 1);
    if (lit)
    {
      continue;
    }
    if ((*((int *) ((((char *) skip) + ((int) (&((LightData *) 0)->exclude_word37))) - 0x88))) == 0x30)
    {
      lit = 1;
    }
    if (lit)
    {
      continue;
    }
    for (i = 0; i < 4; i++)
    {
      if (score < near[i].score)
      {
        if (i < 3)
        {
          memmove(&near[i + 1], &near[i], (3 - i) * (sizeof(LitNear)));
        }
        near[i].light = cand;
        near[i].score = score;
        break;
      }
      if (near[i].light == 0)
      {
        near[i].light = cand;
        near[i].score = score;
        break;
      }
    }

  }

  for (i = 0; i < 4; i = next)
  {
    near_off = i * 8;
    next = i + 1;
    j = 3;
    slot = &actor_light_slots[i];
    light = (void **) ((((char *) actor_light_slots) + 4) + (i * 24));
    for (; j >= 0; j--)
    {
      memset(&scratch, 0, sizeof(scratch));
      RpLightSetColor(*light, &scratch.offset);
      obj = (RwObject *) (*light);
      obj->flags = 0;
      light++;
    }

    {
      int off;
      void **slotp;
      off = 24;
      off = i * off;
      slotp = (void **) (((char *) actor_light_slots) + off);
      nearp = (Actor **) (((char *) near) + near_off);
      *slotp = 0;
    }
    if ((*nearp) != 0)
    {
      actor_light_slot_setup(i, *nearp, 0xffffffff);
    }
  }

}
