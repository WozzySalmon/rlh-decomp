/* corona_init: decomp-permuter's try (2026-11-22): 0 words differ from the original's, where src/corona_init.c has 2.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void corona_init(Actor *actor)
{
  Corona *corona;
  int offset;
  unsigned int type;
  CoronaColour colour;
  int count;
  int first;
  int i;
  float *src;
  CoronaPoint *dst;
  Spline *sp;
  void *pts;
  int step32;
  int step16;
  int index;
  int prod;
  int total;
  int stride;
  CoronaPoint *points;
  if (!corona_ready)
  {
    corona_reset();
  }
  if (corona_count >= 16)
  {
    return;
  }
  actor = (Actor *) ((CoronaData *) (((char *) actor) + 0x168));
  type = ((CoronaData *) actor)->point_set;
  if (type >= 512)
  {
    return;
  }
  count = camera_spline_table[type].count;
  if (count == 0)
  {
    return;
  }
  first = corona_alloc_points(&count);
  if (first < 0)
  {
    return;
  }
  offset = corona_count * (sizeof(Corona));
  corona = (Corona *) (((char *) coronas) + offset);
  ((CoronaData *) actor)->index = corona_count;
  colour.r = (*((volatile unsigned int *) (&((CoronaData *) actor)->colour))) >> 16;
  corona->size = ((CoronaData *) actor)->size;
  colour.b = ((unsigned char *) (&((CoronaData *) actor)->colour))[0];
  colour.g = ((unsigned char *) (&((CoronaData *) actor)->colour))[1];
  if (((CoronaData *) actor)->alpha < 0)
  {
    ((CoronaData *) actor)->alpha = 0;
  }
  else
    if (((CoronaData *) actor)->alpha > 255)
  {
    ((CoronaData *) actor)->alpha = 255;
  }
  colour.alpha = ((CoronaData *) actor)->alpha;
  corona->colour = colour;
  corona->points = &corona_points[first];
  corona->count = count;
  if (bitmap_slots[52] == 0)
  {
    bitmap_slot_load_default("corona.bmp", "coronaMask.bmp", 52);
  }
  if (bitmap_slots[52] == 0)
  {
    return;
  }
  i = 0;
  points = corona->points;
  corona->texture = bitmap_slots[52];
  corona->texture_word = *((int *) bitmap_slots[52]);
  if (count > 0)
  {
    i = 0;
    do
    {
      sp = (Spline *) (((unsigned int) (type * (sizeof(Spline)))) + ((unsigned int) camera_spline_table));
      step32 = i * 32;
      pts = sp->points;
      step16 = i * 16;
      dst = (CoronaPoint *) ((CoronaPoint *) (((unsigned int) step16) + ((unsigned int) points)));
      src = (float *) ((float *) (((unsigned int) step32) + ((unsigned int) pts)));
      dst->x = src[0];
      dst->y = src[1];
      dst->z = src[2];
    }
    while ((++i) < count);
  }
  index = ((CoronaData *) actor)->index;
  total = corona_count;
  stride = 28;
  prod = index * stride;
  coronas[index].active = 1;
  *((void **) (&corona_count)) = (void *) ((long) (total + 1));
}
