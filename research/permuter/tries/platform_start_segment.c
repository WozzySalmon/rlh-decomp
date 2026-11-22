/* platform_start_segment: decomp-permuter's try (2026-11-22): 17 words differ from the original's, where src/platform_start_segment.c has 18.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void platform_start_segment(Actor *platform, Actor *target)
{
  PlatformData *d;
  RwV3d here;
  RwV3d stop;
  RwV3d delta;
  RwV3d forward __attribute__((aligned(16)));
  float new_var;
  RwV3d facing;
  RwV3d *p;
  float distance;
  if (!target)
  {
    return;
  }
  d = (PlatformData *) (((char *) platform) + 0x168);
  if (!d->turntable)
  {
    p = (platform->attach) ? (actor_target_position(platform->attach)) : (&platform->pos);
    here.x = p->x;
    here.y = p->y;
    here.z = p->z;
    platform_stop_position(&stop, d->target_stop);
    delta.x = stop.x - here.x;
    delta.y = stop.y - here.y;
    delta.z = stop.z - here.z;
    {
      float *pa = (float *) (&forward);
      pa[0] = delta.x;
      pa[1] = delta.y;
      pa[2] = delta.z;
      asm __volatile__("lqc2 $vf5, 0(%1)\n\tvmul.xyz $vf4, $vf5, $vf5\n\tvaddy.x $vf4, $vf4, $vf4\n\tvaddz.x $vf4, $vf4, $vf4\n\tvsqrt Q, $vf4x\n\tvwaitq\n\tcfc2 $2, $vi22\n\tmtc1 $2, %0" : "=f"(distance) : "r"(pa) : "memory");
    }
    {
      RwV3d *fw;
      float angle;
      float fx;
      float fy;
      float fz;
      float remain_f;
      float steps_f;
      float rate_f;
      if (platform->attach)
      {
        fw = (RwV3d *) (((char *) path_point_position(platform->attach)) + 0x20);
        fx = fw->x;
      }
      else
      {
        fw = &platform->forward;
        fx = fw->x;
      }
      forward.y = fw->y;
      forward.x = fx;
      forward.z = fw->z;
      platform_stop_facing(&facing, d->target_stop);
      angle = acosf(((facing.x * forward.x) + (facing.y * forward.y)) + (facing.z * forward.z));
      if (angle < 0.0f)
      {
        angle = angle + 6.2831855f;
      }
      remain_f = (float) ((int) ((angle * 2048.0f) / 6.2831855f));
      steps_f = (float) ((int) ((distance / d->speed) * 30.0f));
      d->remaining = remain_f;
      rate_f = (float) ((int) (remain_f / steps_f));
      d->rate = rate_f;
    }
  }
  else
  {
    RwV3d *fw;
    float fx;
    float fy;
    float fz;
    float a_cur;
    float a_next;
    float a_now;
    float diff;
    float t;
    platform_stop_facing(&here, d->current_stop);
    platform_stop_facing(&stop, d->target_stop);
    if (platform->attach)
    {
      fw = (RwV3d *) (((char *) path_point_position(platform->attach)) + 0x20);
      fx = fw->x;
    }
    else
    {
      fw = &platform->forward;
      fx = fw->x;
    }
    delta.y = fw->y;
    delta.x = fx;
    delta.z = fw->z;
    {
      float deg = 57.295776f;
      float zero = 0.0f;
      new_var = here.z;
      a_cur = atan2f(here.x, new_var) * deg;
      if (a_cur < zero)
      {
        a_cur = a_cur + 360.0f;
      }
      a_next = atan2f(stop.x, stop.z) * deg;
      if (a_next < zero)
      {
        a_next = a_next + 360.0f;
      }
      a_now = atan2f(delta.x, delta.z) * deg;
      if (a_now < zero)
      {
        a_now = a_now + 360.0f;
      }
      d->remaining = a_now;
      t = (a_now + a_next) - a_cur;
      d->target_angle = t;
      if (t < zero)
      {
        d->target_angle = t + 360.0f;
      }
      else
        if (360.0f < t)
      {
        d->target_angle = t - 360.0f;
      }
      diff = __builtin_fabsf(d->target_angle - d->remaining);
      if (180.0f < diff)
      {
        if (d->remaining < d->target_angle)
        {
          d->rate = (-d->speed) * 0.033333335f;
        }
        else
        {
          d->rate = d->speed * 0.033333335f;
        }
      }
      else
        if (d->target_angle < d->remaining)
      {
        d->rate = (-d->speed) * 0.033333335f;
      }
      else
      {
        d->rate = d->speed * 0.033333335f;
      }
    }
  }
  p = (platform->attach) ? (actor_target_position(platform->attach)) : (&platform->pos);
  here.x = p->x;
  here.y = p->y;
  here.z = p->z;
  {
    ActorQuery query;
    Actor *found;
    actor_query_init_ret(&query, 0, &here, platform->bounding_radius, 360.0f);
    actor_query_set_filter(&query, 0xa7);
    actor_query_set_options(&query, 1);
    while ((found = actor_query_iterate(&query)) != 0)
    {
      if ((found->flags2 & 8) && (found->kind == 0x05))
      {
        RwV3d *op = (found->attach) ? (actor_target_position(found->attach)) : (&found->pos);
        platform_rider_lift = op->y - here.y;
      }
    }

  }
}
