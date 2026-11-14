/* bodies_resolve_contacts: decomp-permuter's try (2026-11-13): 52 words differ from the original's, where src/bodies_resolve_contacts.c has 59.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void bodies_resolve_contacts(void)
{
  int last = (*collision_body_list()) - 1;
  Body **new_var[2];
  Body ***new_var2;
  for (new_var[0] = *((Body ***) (((char *) (&body_pool)) + 0x18)); new_var[0] < ((*((Body ***) (((char *) (&body_pool)) + 0x18))) + last); new_var[0]++)
  {
    if (!(*new_var[0])->in_contact_list)
    {
      continue;
    }
    for (new_var[1] = new_var[0] + 1; new_var[1] <= ((*(new_var2 = (Body ***) (((char *) (&body_pool)) + 0x18))) + last); new_var[1]++)
    {
      if ((*new_var[1])->in_contact_list)
      {
        body_resolve_contact(*new_var[0], *new_var[1]);
      }
    }

  }

}
