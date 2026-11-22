/* hud_death_hide_objects: decomp-permuter's try (2026-11-22): 0 words differ from the original's, where src/hud_death_hide_objects.c has 30.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void hud_death_hide_objects(void)
{
  int index;
  for (index = 0x104; index < 0x172; index++)
  {
    MenuModel *model = hud_object(index);
    int changed;
    int i;
    if (!model)
    {
      continue;
    }
    changed = 0;
    for (i = 0; i < 10; i++)
    {
      int next;
      int alpha;
      if (model->colours[i].colour == 0)
      {
        continue;
      }
      if (model->colours[i].current < model->colours[i].fade_to)
      {
        alpha = model->colours[i].alpha;
        next = model->colours[i].current;
        next = next + alpha;
        changed = 1;
        model->colours[i].current = (next < model->colours[i].fade_to) ? (next) : (model->colours[i].fade_to);
      }
      else
        if (model->colours[i].fade_to < model->colours[i].current)
      {
        alpha = model->colours[i].alpha;
        next = model->colours[i].current - alpha;
        changed = 1;
        model->colours[i].current = (model->colours[i].fade_to < next) ? (next) : (model->colours[i].fade_to);
      }
      if (changed)
      {
        unsigned char *p = model->colours[i].colour + 4;
        Rgba t;
        t.c[0] = p[0];
        t.c[2] = p[2];
        t.c[1] = p[1];
        t.c[3] = model->colours[i].current;
        *((Rgba *) (model->colours[i].colour + 4)) = t;
      }
    }

  }

}
