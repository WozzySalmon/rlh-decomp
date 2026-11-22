/* actor_select_lights: decomp-permuter's try (2026-11-22): 13 words differ from the original's, where src/actor_select_lights.c has 80.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void actor_select_lights(Actor *self)
{
  AnimState *anim = self->anim;
  RpAtomic *atomic;
  float *sphere;
  LightNear near[4];
  ActorQuery query;
  LightData *data;
  RwV3d *from;
  RwV3d *to;
  LightScratch scratch;
  Actor *cand;
  void **light;
  float radius;
  float score;
  float intensity;
  float lit_radius;
  int prelit;
  int excluded;
  int i;
  int j;
  if (!anim)
  {
    return;
  }
  if (!anim->clump)
  {
    return;
  }
  for (i = 0; i < 4; i++)
  {
    near[i].light = 0;
    near[i].score = 0.0f;
  }

  atomic = model_first_atomic(anim->clump);
  if (!atomic)
  {
    return;
  }
  sphere = rw_bounding_sphere_world(atomic);
  prelit = 0;
  if ((atomic->geometry != 0) && (self->kind != 0x18))
  {
    if (atomic->geometry->flags & 8)
    {
      prelit = 1;
    }
  }
  radius = (15.0f < sphere[3]) ? (sphere[3]) : (15.0f);
  actor_query_init_ret(&query, (int) self, (RwV3d *) sphere, radius, 0.0f);
  actor_query_set_kind(&query, 0x11);
  while ((cand = actor_query_iterate(&query)) != 0)
  {
    LightSkip *skip;
    int *kinds;
    int *types;
    int *entities;
    float dx;
    float dy;
    float dz;
    data = (LightData *) (((char *) cand) + 0x168);
    skip = (LightSkip *) (((char *) data) + 0x88);
    kinds = skip->kinds;
    types = skip->types;
    entities = skip->entities;
    from = (self->attach) ? (actor_target_position(self->attach)) : (&self->pos);
    to = (cand->attach) ? (actor_target_position(cand->attach)) : (&cand->pos);
    dx = from->x - to->x;
    dy = from->y - to->y;
    dz = from->z - to->z;
    scratch.offset.x = dx;
    scratch.offset.y = dy;
    scratch.offset.z = dz;
    score = ((dx * dx) + (dy * dy)) + (dz * dz);
    score -= (data->radius * data->radius) + (self->bounding_radius * self->bounding_radius);
    if (data->on == 0)
    {
      continue;
    }
    if ((data->flags ^ 1) & 1)
    {
      continue;
    }
    excluded = 0;
    for (i = 0; i < 4; i++)
    {
      if ((((kinds[i] != 0) && (self->kind == kinds[i])) || ((types[i] != 0) && (self->type == types[i]))) || ((entities[i] != (-1)) && (actor_by_decl_index(entities[i]) == self)))
      {
        excluded = 1;
        break;
      }
    }

    if (prelit && (kinds[3] == 0x30))
    {
      excluded = 1;
    }
    if (excluded)
    {
      continue;
    }
    for (i = 0; i < 4; i++)
    {
      if (score < near[i].score)
      {
        if (i < 3)
        {
          memmove(&near[i + 1], &near[i], (3 - i) * (sizeof(LightNear)));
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

  if (((unsigned int) (self->kind - 0x05)) < 3)
  {
    LightFollow *follow = (LightFollow *) (((char *) self) + 0x168);
    follow->best = near[0].light;
    follow->second = 0;
    for (i = 1; i < 4; i++)
    {
      if (near[4 - i].light != 0)
      {
        follow->second = near[i].light;
        break;
      }
    }

  }
  self->tone_a = 0.0f;
  for (i = 0; i < 4; i++)
  {
    light = (void **) ((actor_light_slots + (i * 24)) + 4);
    for (j = 0; j < 4; j++)
    {
      memset(&scratch, 0, sizeof(scratch));
      RpLightSetColor(*light, &scratch.offset);
      ((RwObject *) (*light))->flags = 0;
      light++;
    }

    actor_light_slots[i].light = 0;
    if (near[i].light != 0)
    {
      intensity = actor_light_slot_setup(i, near[i].light, self->tint);
      data = (LightData *) (((char *) near[i].light) + 0x168);
      if (data->type == 0x54)
      {
        self->tone_a += intensity;
      }
      else
        if (near[i].score < 0.0f)
      {
        lit_radius = data->radius;
        self->tone_a += (intensity * (-near[i].score)) / (lit_radius * lit_radius);
      }
    }
  }

}
