/* fire_init: decomp-permuter's try (2026-11-22): 15 words differ from the original's, where src/fire_init.c has 44.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void fire_init(Actor *actor)
{
  char *d = ((char *) actor) + 0x168;
  int new_var;
  if ((*((int *) (d + 40))) != 0U)
  {
    Region *region = &region_table[*((int *) (d + 40))];
    unsigned int count = *((unsigned int *) (&region->point_count));
    float *point;
    float box[8];
    unsigned int i;
    float *mx;
    RwV3d *centre;
    float ly;
    float hy;
    float vy;
    float vz;
    box[0] = 999999.0f;
    box[1] = 999999.0f;
    box[2] = 999999.0f;
    box[4] = -999999.0f;
    mx = &box[4];
    *((float *) (&mx[2])) = -999999.0f;
    *((float *) (&mx[1])) = -999999.0f;
    point = region->points;
    for (i = 0; i < count; i++, point += 2)
    {
      box[0] = (point[0] > box[0]) ? (box[0]) : (point[0]);
      box[1] = (point[1] > box[1]) ? (box[1]) : (point[1]);
      box[2] = (point[1] > box[2]) ? (box[2]) : (point[1]);
      box[4] = (point[0] < box[4]) ? (box[4]) : (point[0]);
      box[5] = (point[1] < box[5]) ? (box[5]) : (point[1]);
      box[6] = (point[1] < box[6]) ? (box[6]) : (point[1]);
    }

    centre = &(*((RwV3d *) (((char *) actor) + 0x1c8)));
    *((float *) (d + 96)) = box[4] + box[0];
    ly = box[1];
    new_var = 2;
    hy = box[5];
    centre->y = hy + ly;
    centre->z = box[6] + box[new_var];
    *((float *) (d + 96)) = (*((float *) (d + 96))) * 0.5f;
    vy = centre->y;
 do { } while (0);
    vz = centre->z;
    centre->y = vy * 0.5f;
    centre->z = vz * 0.5f;
    *((float *) (d + 112)) = vu0_sqrt(((box[4] - (*((float *) (d + 96)))) * (box[4] - (*((float *) (d + 96))))) + ((box[6] - (*((float *) (d + 104)))) * (box[6] - (*((float *) (d + 104))))));
  }
  *((float *) (d + 88)) = 0;
  *((int *) (d + 80)) = 0;
}
