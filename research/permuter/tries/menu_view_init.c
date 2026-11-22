/* menu_view_init: decomp-permuter's try (2026-11-22): 6 words differ from the original's, where src/menu_view_init.c has 18.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void menu_view_init(void)
{
  RwV3d zero;
  int c_one = 1;
  MenuViewState *s = &menu_view_state;
  RwV3d *o = &s->origin;
  int k;
  int new_var;
  int *new_var2;
  zero.x = 0.0f;
  zero.y = 0.0f;
  zero.z = 0.0f;
  o->x = zero.x;
  o->y = zero.x;
  o->z = zero.x;
  s->zero_04 = 0;
  s->one_14 = c_one;
  *((void **) (&menu_view_state.clip)) = (void *) 256;
  s->mode = 167;
  s->zero_1c = 0;
  s->zero_24 = 0;
  s->scale_48 = 1.0f;
  s->zero_54 = 0;
  s->zero_40 = zero.x;
  s->zero_50 = 0;
  s->zero_08 = 0;
  s->scale_4c = 1.0f;
  s->one_18 = c_one;
  s->zero_0c = 0;
  s->zero_20 = 0;
  s->zero_60 = 0;
  {
    int m;
    for (m = 109; m != (-1); m--)
    {
      ;
    }

  }
  {
    int m2;
    int m2_next;
    m2 = 5;
    next_m2:
    m2_next = m2 - 1;

    do
    {
    }
    while (0);
    k = 19;
    do
    {
    }
    while (0);
    next_k2:
    k--;

    m2 = -1;
    if (k != m2)
    {
      goto next_k2;
    }
    m2 = m2_next;
    if (m2 != k)
    {
      goto next_m2;
    }
  }
  {
    int m3;
    int m3_next;
    m3 = 0;
    next_m3:
    m3_next = m3 - 1;

    do
    {
    }
    while (0);
    k = 19;
    do
    {
    }
    while (0);
    next_k3:
    k--;

    m3 = -1;
    if (k != m3)
    {
      goto next_k3;
    }
    m3 = m3_next;
    if (m3 != k)
    {
      goto next_m3;
    }
  }
  {
    TextInit *row;
    TextInit *next;
    int outer;
    int outer_next;
    int lim;
    row = (TextInit *) menu_quick_slot_texts;
    outer = 0;
    lim = -1;
    ploop1:
    outer_next = outer - 1;

    next = row + 18;
    k = 17;
    do
    {
    }
    while (0);
    pinner1:
    row->text = 0;

    k--;
    row->x = 0;
    row->y = 0;
    row++;
    if (k != lim)
    {
      goto pinner1;
    }
    outer = outer_next;
    if (outer != lim)
    {
      row = next;
      goto ploop1;
    }
    row = (TextInit *) menu_tab_texts;
    outer = 0;
    lim = 0;
    lim--;
    ploop2:
    outer_next = outer - 1;

    next = row + 18;
    k = 17;
    do
    {
    }
    while (0);
    new_var = 0;
    pinner2:
    row->text = 0;

    k--;
    row->x = new_var;
    row->y = 0;
    row++;
    if (k != lim)
    {
      goto pinner2;
    }
    outer = outer_next;
    if (outer != lim)
    {
      row = next;
      goto ploop2;
    }
    row = (TextInit *) menu_automap_texts;
    outer = 5;
    lim = 0;
    lim--;
    ploop3:
    outer_next = outer - 1;

    next = row + 18;
    k = 17;
    do
    {
    }
    while (0);
    pinner3:
    row->text = 0;

    k--;
    row->x = 0;
    row->y = new_var;
    row++;
    if (k != lim)
    {
      goto pinner3;
    }
    new_var2 = &outer_next;
    outer = *new_var2;
    if (outer != lim)
    {
      row = next;
      goto ploop3;
    }
  }
  camera_reset_menu(&ui_saved_camera);
}
