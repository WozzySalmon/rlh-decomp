/* impact_spark_streak_add: decomp-permuter's try (2026-11-22): 25 words differ from the original's, where src/impact_spark_streak_add.c has 37.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void impact_spark_streak_add(RwV3d *position, RwV3d *velocity, unsigned char *colour, int rising, int mote, float seconds, float gravity)
{
  unsigned char *col = colour;
  float secs = seconds;
  float grav = gravity;
  int burst_index;
  SparkBurst *burst;
  SparkBurst *b2;
  float *keys;
  int seg_units = spark_particle_next * 8;
  SparkParticle *particle;
  int life;
  int k;
  RwV3d v;
  SparkSegment *s;
  memset(&spark_bursts[spark_burst_next], 0, sizeof(SparkBurst));
  grav = (-grav) * (1.0f / 30.0f);
  grav = grav * (1.0f / 30.0f);
  life = (int) (secs * 30.0f);
  burst_index = spark_burst_next;
  burst = &spark_bursts[burst_index];
  burst->active = 1;
  burst->life = life;
  burst->life_total = life;
  burst->gravity = grav;
  burst->particle = &spark_particles[spark_particle_next];
  burst->mote = mote;
  if (mote && bitmap_slots[1])
  {
    void **tex = (void **) bitmap_slots[1];
    burst->raster = *tex;
    burst->texture = tex;
  }
  keys = &spark_bursts[burst_index].colour[0][0];
  if (col)
  {
    for (k = 0; k < 5; k++)
    {
      float *key = keys + (k * 4);
      key[0] = (float) col[2];
      key[1] = (float) col[1];
      key[2] = (float) col[0];
      if (!rising)
      {
        key[3] = (((float) col[3]) * ((float) (4 - k))) * 0.25f;
      }
      else
      {
        key[3] = (((float) col[3]) * ((float) k)) * 0.25f;
      }
    }

  }
  else
  {
    int i;
    for (i = 0; i < 5; i++)
    {
      memcpy(keys + (i * 4), spark_default_colours[i], 4 * (sizeof(float)));
    }

  }
  v.x = velocity->x * (1.0f / 30.0f);
  v.y = velocity->y * (1.0f / 30.0f);
  v.z = velocity->z * (1.0f / 30.0f);
  b2 = &spark_bursts[burst_index];
  particle = b2->particle;
  particle->velocity.x = v.x;
  s = (SparkSegment *) (((char *) spark_segments) + (seg_units * 36));
  particle->segments = s;
  {
    RwV3d *pv = &particle->velocity;
    pv->y = v.y;
    pv->z = v.z;
  }
  if (!mote)
  {
    int n;
 do { for (n = 3; n >= 0; n--) { v.x = position->x; v.y = position->y; v.z = position->z; s->from = v; v.x = position->x; v.y = position->y; v.z = position->z; s->to = v; s++; } } while (0);
    do
    {
    }
    while (0);
  }
  {
    SparkBurst *tb = &spark_bursts[burst_index];
    tb->particle->position.x = position->x;
    spark_burst_next = (spark_burst_next + 1) % 32;
    tb->particle->position.y = position->y;
    tb->particle->position.z = position->z;
  }
  spark_particle_next = (spark_particle_next + 1) % 256;
}
