/* armor_charger_message: decomp-permuter's try (2026-11-14): 25 words differ from the original's, where src/armor_charger_message.c has 36.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
int armor_charger_message(Actor *actor, int a1, int message, void *data, void *data2)
{
  int *d = (int *) (((char *) actor) + 0x168);
  int *charge;
  int given;
  if (message != 0x29)
  {
    given = 0;
    return scriptent_use_message(actor, a1, message, data, data2);
  }
  asm("" : "+r"(d));
  actor_send_message(controlled_actor, actor, 0x8e, *(d + (0x3c / 4)), &given);
  if (given != 0)
  {
    *(d + (0x3c / 4)) -= given;
    if ((*(d + (0x3c / 4))) == 0)
    {
      actor_change_model(actor, d[0x38 / 4]);
      *((int *) (((char *) actor) + 0x270)) = 2;
    }
  }
  return 1;
}
