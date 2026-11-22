/* creature_go_to_ambush: decomp-permuter's try (2026-11-22): 59 words differ from the original's, where src/creature_go_to_ambush.c has 60.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
int creature_go_to_ambush(Creature *creature, Actor *point)
{
  Actor *self = (Actor *) creature;
  char *data = ((char *) self) + 0x168;
  RwV3d *p;
  float new_var;
  RwV3d *mt;
  if (kind_lists[0x38].first != 0)
  {
    if (point == 0)
    {
      AmbushPointData *d;
      point = actor_find_by_route((Actor *) creature, 0x38, -1, 0);
      if (point != 0)
      {
        d = (AmbushPointData *) (((char *) point) + 0x168);
        creature->route_flags |= 0x20000000;
        creature->route_goal = (RwV3d *) actor_nearest_path_node_toward(point, self);
        creature->route_node = actor_nearest_path_node_toward(self, point);
        p = (*((Actor **) (((char *) point) + 0xa4))) ? (actor_target_position(*((Actor **) (((char *) point) + 0xa4)))) : (&point->pos);
        mt = &creature->move_target;
        creature->move_target.x = p->x;
        mt->y = p->y;
        mt->z = p->z;
        if (d->node_index != (-1))
        {
          d->spot = (RwV3d *) path_node_by_index(d->node_index);
        }
        else
        {
          d->spot = creature->route_goal;
        }
      }
      else
      {
        return 0;
      }
      p = (*((Actor **) (((char *) point) + 0xa4))) ? (actor_target_position(*((Actor **) (((char *) point) + 0xa4)))) : (&point->pos);
      creature->move_target.x = p->x;
      creature->target = point;
      mt->y = p->y;
      mt->z = p->z;
      *((float *) (data + 0x68)) = 0.25f;
      if (((creature->state != 0x8000008) && (creature->state != 0x8000027)) && (creature->state != 0x1800000b))
      {
        creature->state = 0x9000000b;
      }
      else
      {
        creature->prev_state = 0x9000000b;
      }
    }
    else
    {
      RwV3d pos;
      RwV3d fwd;
      RwV3d up;
      RwV3d argpos;
      RwV3d argfwd;
      RwV3d argup;
      AmbushPointData *d;
      RwV3d *a;
      RwV3d *b;
      RwV3d *c;
      float fx;
      d = (AmbushPointData *) (((char *) point) + 0x168);
      a = (point->attach) ? (actor_target_position(point->attach)) : (&point->pos);
      pos.x = a->x;
      pos.y = a->y;
      pos.z = a->z;
      if (self->attach)
      {
        b = &path_point_position(self->attach)->at;
        fx = b->x;
      }
      else
      {
        fx = self->forward.x;
        b = &self->forward;
      }
      fwd.x = fx;
      fwd.y = b->y;
      fwd.z = b->z;
      if (self->attach)
      {
        c = &path_point_position(self->attach)->up;
        fx = c->x;
      }
      else
      {
        fx = self->up.x;
        c = &self->up;
      }
      up.x = fx;
      up.y = c->y;
      up.z = c->z;
      argpos.x = pos.x;
      argpos.y = pos.y;
      argpos.z = pos.z;
      argfwd.x = fwd.x;
      new_var = fwd.z;
      argfwd.y = fwd.y;
      argfwd.z = new_var;
      argup.x = up.x;
      argup.y = up.y;
      argup.z = up.z;
      actor_place_oriented(self, &argpos, &argfwd, &argup);
      if (d->node_index != (-1))
      {
        d->spot = (RwV3d *) path_node_by_index(d->node_index);
      }
      else
      {
        d->spot = (RwV3d *) actor_nearest_path_node_toward(point, self);
      }
      *((Actor **) (data + 0xec)) = point;
      creature_ambush_pose(creature, point);
    }
  }
  return 1;
}
