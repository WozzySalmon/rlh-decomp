/* item_serialize: decomp-permuter's try (2026-11-15): 0 words differ from the original's, where src/item_serialize.c has 34.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
int item_serialize(Actor *actor, int mode, char *buffer)
{
  unsigned int bits = actor->flags & 0x0d0fc8bd;
  char *new_var;
  new_var = buffer;
  buffer += serialize_u32(&bits, buffer, mode);
  actor->flags = (actor->flags & 0xf2f03742) | bits;
  buffer += serialize_u32(&((Weapon *) actor)->stack_count, buffer, mode);
  return buffer - new_var;
}
