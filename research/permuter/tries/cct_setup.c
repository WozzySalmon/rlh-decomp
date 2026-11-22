/* cct_setup: decomp-permuter's try (2026-11-22): 1 words differ from the original's, where src/cct_setup.c has 5.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void cct_setup(Actor *cct)
{
  int *new_var;
  CctData *d = (CctData *) (((char *) cct) + 0x168);
  int fb;
  int fa;
  int r4;
  int ad;
  int fu;
  new_var = &d->flag_b;
  fb = *new_var;
  fa = d->flag_a;
  cct_screen.flag_b = fb;
  r4 = d->row_4;
  ad = d->actor_decl;
  cct_screen.slot = 3;
  *((int *) (&cct_screen.cct)) = (int) cct;
  fu = d->flag_use;
  cct_screen.actor_decl = ad;
  cct_screen.flag_a = fa;
  cct_screen.row_4 = r4;
  *((int *) (&cct_screen.robot)) = (int) (&d->robot);
  cct_screen.flag_use = fu;
  matrix_identity(&cct_menu_matrix);
  cct_menu_matrix.pos.z = -0.44f;
  *((AlignedMatrix *) (&cct_cursor_matrix)) = *((AlignedMatrix *) (&cct_menu_matrix));
  cct_cursor_matrix.pos.z = cct_cursor_matrix.pos.z + 0.01f;
  cct_row_y[0] = 0.066f;
  cct_row_y[1] = 0.0225f;
  cct_row_y[2] = -0.021f;
  cct_row_y[3] = -0.0645f;
  cct_menu_flags();
}
