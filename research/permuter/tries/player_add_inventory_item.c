/* player_add_inventory_item: decomp-permuter's try (2026-11-15): 3 words differ from the original's, where src/player_add_inventory_item.c has 6.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
Weapon *player_add_inventory_item(Player *p, Weapon *item)
{
  int new_var;
  int new_var2;
  new_var = 80;
  if (actor_is_weapon(item))
  {
    int idx = item->actor.type - 0x11f;
    Weapon *have = ((struct ItemAndWeaponTables *) item_table)->weapons[idx];
    char *d = ((char *) item) + 0x168;
    int i;
    if ((have != 0) && (have != item))
    {
      new_var2 = 2;
      if (((((unsigned int) (have->actor.type - 0x120)) >= new_var2) && (!((*((int *) (d + 188))) > 0))) && (have->actor.type != 0x126))
      {
        ((struct ItemAndWeaponTables *) item_table)->ammo_reserve[idx] += *((int *) (d + 36));
      }
      actor_send_message(&item->actor, 0, 0x12, 0, 0);
      return ((struct ItemAndWeaponTables *) item_table)->weapons[idx];
    }
    *((unsigned char *) (d + 228)) = inventory_weapon_count();
    item = inventory_take_into_slot(item, idx);
    if (item->actor.type == 0x120)
    {
      ((struct ItemAndWeaponTables *) item_table)->ammo_reserve[idx] = item_template_find(0x120)->type;
      item->actor.type++;
      item->actor.type--;
    }
    if (item->actor.type == 0x121)
    {
      ((struct ItemAndWeaponTables *) item_table)->ammo_reserve[idx] = item_template_find(0x121)->type;
    }
    for (i = 0; i < 3; i++)
    {
      if (((int *) item_table)[new_var + i] == (-1))
      {
        ((int *) item_table)[new_var + i] = inventory_item_slot(item);
        i = 3;
      }
    }

  }
  else
  {
    unsigned int ammo = item->actor.type - 0x135;
    if (ammo < 0x13)
    {
      ((struct ItemAndWeaponTables *) item_table)->ammo_reserve[ammo] += item->mode_flags;
      actor_send_message(&item->actor, 0, 0x12, 0, 0);
      return 0;
    }
    if (((unsigned int) (item->actor.type - 0x118)) < 5)
    {
      actor_send_message(&item->actor, controlled_actor, 6, 0, 0);
      return 0;
    }
    item = inventory_add_item(item);
  }
  if (item)
  {
    item->actor.flags |= 0x8;
    player_weapon_attach(p, item);
  }
  return item;
}
