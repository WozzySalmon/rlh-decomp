/* actor_model_center: decomp-permuter's try (2026-11-22): 0 words differ from the original's, where src/actor_model_center.c has 18.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void actor_model_center(Actor *actor, RwV3d *out)
{
  int new_var;
  RwMatrix *m;
  RwV3d *pos;
  new_var = 0x120;
  m = (actor->attach) ? ((RwMatrix *) path_point_position(actor->attach)) : ((RwMatrix *) ((RwMatrix *) (((char *) actor) + 0x60)));
  if (0.0f <= m->up.y)
  {
    pos = (actor->attach) ? (actor_target_position(actor->attach)) : (&actor->pos);
    out->x = pos->x + (*((RwV3d *) (((char *) actor) + new_var))).x;
    out->y = pos->y + (*((RwV3d *) (((char *) actor) + new_var))).y;
    out->z = pos->z + (*((RwV3d *) (((char *) actor) + new_var))).z;
  }
  else
  {
    pos = (actor->attach) ? (actor_target_position(actor->attach)) : (&actor->pos);
    out->x = pos->x - (*((RwV3d *) (((char *) actor) + new_var))).x;
    out->y = pos->y - (*((RwV3d *) (((char *) actor) + new_var))).y;
    out->z = pos->z - (*((RwV3d *) (((char *) actor) + new_var))).z;
  }
}
