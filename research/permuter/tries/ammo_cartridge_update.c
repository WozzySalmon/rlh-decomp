/* ammo_cartridge_update: decomp-permuter's try (2026-11-22): 5 words differ from the original's, where src/ammo_cartridge_update.c has 18.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void ammo_cartridge_update(Cartridge *cartridge)
{
  Actor *actor = &cartridge->actor;
  CartridgeRecord *r = &cartridge->r;
  RwV3d *base;
  RwV3d p;
  if (r->bounces >= 0)
  {
    r->velocity.y = r->velocity.y - 0.01088889f;
    base = (actor->attach) ? (actor_target_position(actor->attach)) : (&actor->pos);
    p.x = base->x;
    p.y = base->y;
    p.z = base->z;
    p.x = p.x + r->velocity.x;
    p.y = p.y + r->velocity.y;
    p.z = p.z + r->velocity.z;
    if (p.y < r->floor_height)
    {
      if ((r->bounces == 0) && (r->sound != 0))
      {
        actor_play_sound(r->sound, 0, (int) (&p), 0.0f, 0.0f, 0);
      }
      if (r->bounces < 2)
      {
        p.y = r->floor_height;
        r->bounces = r->bounces + 1;
        r->velocity.y = __builtin_fabsf(r->velocity.y) * 0.35f;
      }
      else
      {
        actor_delete(actor);
        return;
      }
    }
    {
      RwV3d *pos = &actor->pos;
      base = pos;
      actor->pos.x = p.x;
      pos->y = p.y;
      base->z = p.z;
    }
    actor->flags |= 0x2000000;
    actor_spin_x(actor, (int) ((r->spin * 2048.0f) / 360.0f));
  }
  else
  {
    r->bounces = r->bounces + 1;
  }
}
