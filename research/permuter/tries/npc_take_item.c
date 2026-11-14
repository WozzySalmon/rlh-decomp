/* npc_take_item: decomp-permuter's try (2026-11-13): 18 words differ from the original's, where src/npc_take_item.c has 21.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
int npc_take_item(Actor *actor, Actor *giver)
{
  Actor *item;
  int held = 0;
  RwV3d zero;
  Actor **new_var2;
  RwV3d *velocity;
  char *new_var;
  for (item = actor->first_child; item; item = item->next_child)
  {
    if (((unsigned int) (item->kind - 5)) <= (2 - 1))
    {
      held++;
    }
  }

  if (held == 0)
  {
    npc_hold_item(actor, giver, 11);
  }
  else
    if (held == 1)
  {
    npc_hold_item(actor, giver, 12);
  }
  else
  {
    return 1;
  }
  zero.x = 0.0f;
  zero.z = 0.0f;
  zero.y = 0.0f;
  new_var2 = &giver;
  velocity = (RwV3d *) (((char *) (*new_var2)) + 0xf0);
  velocity->x = zero.x;
  velocity->y = zero.y;
  velocity->z = zero.z;
  if (giver->kind == 5)
  {
    *((int *) (((char *) giver) + 0x270)) = 1;
  }
  else
  {
    new_var = ((char *) giver) + 0x270;
    if (giver->kind == 6)
    {
      *((int *) new_var) = 4;
    }
  }
}
