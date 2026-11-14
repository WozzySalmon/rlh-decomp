/* inv_info_draw: decomp-permuter's try (2026-11-14): 5 words differ from the original's, where src/inv_info_draw.c has 12.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void inv_info_draw(void)
{
  int new_var2;
  RwMatrix matrix;
  RwMatrix turn_x;
  int new_var;
  RwMatrix turn_y;
  char value[16];
  Weapon *item;
  WeaponStats *block;
  WeaponStats *tpl;
  float *m;
  float x0 = 0.08f;
  float step = 0.015f;
  int degrees = 90;
  int count;
  register int filled asm("$19");
  int i;
  register int j asm("$2");
  font_current = 0;
  matrix_identity(&matrix);
  m = (float *) (&matrix);
  m[0] = 0.2f;
  m[5] = 0.2f;
  m[10] = 0.2f;
  m[15] = 0.2f;
  matrix_rotation_x(&turn_x, (degrees * 2048) / 360);
  matrix_rotation_y(&turn_y, (degrees * 2048) / 360);
  matrix_multiply(&turn_x, &turn_y, &turn_x);
  matrix_multiply(&matrix, &matrix, &turn_x);
  matrix.pos.x = x0;
  matrix.pos.y = 0.0205f;
  matrix.pos.z = -0.44f;
  if ((*((MenuView **) automap_show()))->page == 2)
  {
    item = inventory_item_at(inventory_menu.item_index);
  }
  else
  {
    item = inventory_weapon_by_order(inventory_menu.weapon_index);
  }
  if (item == 0)
  {
    return;
  }
  block = (WeaponStats *) (((char *) item) + 0x168);
  if (block == 0)
  {
    return;
  }
  if ((*((MenuView **) automap_show()))->page == 3)
  {
    tpl = (WeaponStats *) item_template_find(item->actor.type);
    if (inv_description_active())
    {
      text_set_clip(185, 310, 350, 615);
      text_from_fb_x(310, 185);
      text_layout(string_lookup(string_table_3bd688, item->actor.type - 109), 0, 0, 1, 0, 1.0f);
    }
    else
    {
      text_set_clip(10, 10, 438, 630);
      count = (tpl->max_damage - tpl->damage) / 2;
      if (count > 0)
      {
        filled = (block->damage - tpl->damage) / 2;
        for (i = 0; i < count; i++)
        {
          if (i < 8)
          {
            j = i;
          }
          else
          {
            j = i - 8;
            matrix.pos.y = -0.0095f;
          }
          matrix.pos.x = x0 + (((float) j) * step);
          if (i < filled)
          {
            ui_model_render(&matrix, model_records[625].clump, 1);
          }
          else
          {
            ui_model_render(&matrix, model_records[343].clump, 1);
          }
        }

        text_from_fb_x(315, 209);
        text_layout(strings_res + 0x6a77, 0, 0, 0, 0, 1.0f);
        sprintf(value, upgrade_value_format, block->damage - tpl->damage);
        text_from_fb_x(570, 209);
        text_layout(value, 0, 0, 0, 0, 1.0f);
      }
      count = (tpl->max_capacity - tpl->capacity) / 2;
      if (count > 0)
      {
        matrix.pos.y = -0.05f;
        filled = (block->capacity - tpl->capacity) / 2;
        new_var = filled;
        for (i = 0; i < count; i++)
        {
          matrix.pos.x = x0 + (((float) i) * step);
          if (i < new_var)
          {
            ui_model_render(&matrix, model_records[627].clump, 1);
          }
          else
          {
            ui_model_render(&matrix, model_records[343].clump, 1);
          }
        }

        text_from_fb_x(315, 267);
        text_layout(strings_res + 0x6a7e, 0, 0, 0, 0, 1.0f);
        sprintf(value, upgrade_value_format, block->capacity - tpl->capacity);
        text_from_fb_x(570, 267);
        text_layout(value, 0, 0, 0, 0, 1.0f);
      }
      count = tpl->max_burst_limit - tpl->burst_limit;
      if (count > 0)
      {
        matrix.pos.y = -0.089f;
        filled = block->burst_limit - tpl->burst_limit;
        new_var2 = filled;
        for (i = 0; i < count; i++)
        {
          matrix.pos.x = x0 + (((float) i) * step);
          if (i < new_var2)
          {
            ui_model_render(&matrix, model_records[626].clump, 1);
          }
          else
          {
            ui_model_render(&matrix, model_records[343].clump, 1);
          }
        }

        text_from_fb_x(315, 303);
        text_layout(strings_res + 0x6a83, 0, 0, 0, 0, 1.0f);
        sprintf(value, upgrade_value_format, block->burst_limit - tpl->burst_limit);
        text_from_fb_x(570, 303);
        text_layout(value, 0, 0, 0, 0, 1.0f);
      }
    }
  }
  else
    if ((*((MenuView **) automap_show()))->page == 2)
  {
    text_set_clip(185, 310, 350, 615);
    text_from_fb_x(310, 185);
    text_layout(string_lookup(string_table_3bd688, item->actor.type - 109), 0, 0, 1, 0, 1.0f);
  }
}
