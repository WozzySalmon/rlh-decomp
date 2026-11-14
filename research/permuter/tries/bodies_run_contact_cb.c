/* bodies_run_contact_cb: decomp-permuter's try (2026-11-14): 34 words differ from the original's, where src/bodies_run_contact_cb.c has 49.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void bodies_run_contact_cb(void)
{
  Body **new_var3[2];
  int new_var2;
  int *new_var;
  new_var = (int *) (((char *) (&body_pool)) + 0x20);
  new_var2 = 0x18;
  new_var3[0] = *((Body ***) (((char *) (&body_pool)) + new_var2));
  new_var2 = 0;
  for (new_var3[1] = new_var3[new_var2]; new_var3[1] <= (new_var3[new_var2] + ((*new_var) - 1)); new_var3[1]++)
  {
    Body *body = *new_var3[1];
    void (*cb)(Body *) = *((void (**)(struct Body *)) (&body->sweep_flag));
    if ((cb && (body->actor->flags & 0x2000000)) && (!(body->actor->flags2 & 8)))
    {
      cb(body);
    }
  }

}
