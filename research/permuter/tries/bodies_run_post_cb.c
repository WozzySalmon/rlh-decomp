/* bodies_run_post_cb: decomp-permuter's try (2026-11-15): 30 words differ from the original's, where src/bodies_run_post_cb.c has 37.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void bodies_run_post_cb(void)
{
  Body **new_var4[2];
  Pool *new_var;
  char *new_var5;
  char *new_var2;
  short new_var6;
  Pool *new_var3;
  new_var5 = ((char *) (&body_pool)) + 0x18;
  new_var6 = 1;
  new_var2 = new_var5;
  new_var4[new_var6] = (*((Body ***) new_var2)) + ((*((int *) (((char *) (new_var3 = new_var)) + 0x20))) - 1);
  for (new_var4[0] = *((Body ***) new_var2); new_var6 = new_var4[0] <= new_var4[new_var6]; new_var4[0]++)
  {
    Body *body = *new_var4[0];
    if (body->post_cb)
    {
      body->post_cb(body);
      new_var = &body_pool;
    }
  }

}
