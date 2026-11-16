/* hud_level_setup: decomp-permuter's try (2026-11-16): 0 words differ from the original's, where src/hud_level_setup.c has 9.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void hud_level_setup(void)
{
  int i;
  MenuModel *object;
  MenuModel *model;
  void *frame;
  ScreenEntry **entry;
  int j;
  memset(&menu_models[260], 0, 22880);
  for (i = 260; i < 370; i++)
  {
    ModelRecord *record = &model_records[i];
    if (record->clump)
    {
      object = hud_object(i);
      model = menu_model(i);
      RpClumpForAllAtomics(record->clump, model_for_each_material, object);
      model->anim.group = i;
      model->anim.clump = record->clump;
      frame = anim_find_frame_by_id(&model->anim, 17);
      if (frame)
      {
        model->anim.interp = rw_frame_hanim_hierarchy(frame);
      }
      else
      {
        model->anim.interp = 0;
      }
      if (model->anim.interp)
      {
        anim_attach_skin(&model->anim, model->anim.interp, frame, 0);
      }
      else
      {
        anim_setup_callbacks(&model->anim);
      }
      if ((((unsigned int) (i - 320)) >= 2) && (i != 325))
      {
        model->anim.rate = 3.0f;
      }
      else
      {
        model->anim.rate = 1.0f;
      }
    }
  }

  entry = screen_table;
  for (j = 68; j >= 0; j--)
  {
    ScreenEntry *screen = *entry;
    if (screen->level_setup)
    {
      entry++;
    }
    else
    {
      entry++;
    }
    if (screen->level_setup)
    {
      screen->level_setup();
    }
  }

}
