/* model_instance_copy: decomp-permuter's try (2026-11-15): 4 words differ from the original's, where src/model_instance_copy.c has 8.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void *model_instance_copy(void *to_, void *from_)
{
  ModelRecord *to = to_;
  ModelRecord *from = from_;
  RwV3d *from_size = &from->size;
  RwV3d *to_size = &to->size;
  RwV3d *from_centre = &from->centre;
  RwV3d *to_centre = &to->centre;
  float *to_extra = (float *) to->unknown_68;
  float *from_extra = (float *) from->unknown_68;
  int i = 19;
  char *src = from->name;
  for (; i != (-1); i--)
  {
    *((char *) to_) = *(src++);
    to_ = ((char *) to_) + 1;
  }

  to->size.x = from->size.x;
  to_size->y = from_size->y;
  to_size->z = from_size->z;
  to->centre.x = from->centre.x;
  to_centre->y = from_centre->y;
  src = from->clump;
  to_centre->z = from_centre->z;
  to->frame_anims = from->frame_anims;
  to->interp = from->interp;
  *((int *) (&to->unknown_4c[0])) = *((int *) (&from->unknown_4c[0]));
  *((int *) (&to->unknown_4c[4])) = *((int *) (&from->unknown_4c[4]));
  to->root_motion = from->root_motion;
  *((int *) to->unknown_58) = *((int *) from->unknown_58);
  to->user_count = from->user_count;
  to->clump = src;
  *((int *) to->unknown_60) = *((int *) from->unknown_60);
  src = from->start_record;
  to->scale = from->scale;
  {
    float *d = to_extra;
    float *e = from_extra;
    int j;
    for (j = 2; j != (-1); j--)
    {
      *(d++) = *(e++);
    }

  }
  to->start_record = src;
  *((Copy64 *) to->frame) = *((Copy64 *) from->frame);
  return to;
}
