/* health_item_message: decomp-permuter's try (2026-11-14): 18 words differ from the original's, where src/health_item_message.c has 23.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
int health_item_message(Actor *actor, Actor *sender, int message, int data, void *reply)
{
  unsigned int *new_var;
  if (data)
  {
    new_var = &((Weapon *) actor)->mode_flags;
  }
  else
  {
    new_var = &((Weapon *) actor)->mode_flags;
  }
  if (message == 0x20)
  {
    actor_send_message(controlled_actor, actor, 0x21, (int) (*new_var), 0);
    return 1;
  }
  if (message == 0x22)
  {
    actor_send_message(actor, 0, 0x12, 0, 0);
    return 1;
  }
  if (message == 0x23)
  {
    message = 0x20;
  }
  return item_message(actor, sender, 0x20, data, reply);
}
