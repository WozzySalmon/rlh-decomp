/* inv_items_draw: decomp-permuter's try (2026-11-22): 13 words differ from the original's, where src/inv_items_draw.c has 15.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void inv_items_draw(void)
{
  int count = inventory_count();
  int rows[7] = {-1, -1, -1, -1, -1, -1, -1};
  float positions[5] = {-0.106f, -0.08f, -0.025f, 0.03f, 0.059f};
  float new_var;
  float data[6];
  char text[16];
  int i;
  Weapon *item;
  float dx;
  float dy;
  float dz;
  int centre;
  int *stack;
  inventory_list_rows(rows);
  for (i = 0; i < 5; i++)
  {
    float scale;
    float middle_scale;
    float ratio;
    float zero;
    item = inventory_item_at(rows[i + 1]);
    if (!item)
    {
      continue;
    }
    ratio = item->actor.box_size_z / item->actor.height;
    zero = 0.0f;
    dy = zero;
    middle_scale = 0.055f;
    dx = zero;
    dz = zero;
    if (2.0f < ratio)
    {
      middle_scale = 0.11f;
    }
    scale = 0.025f;
    if (2.0f < ratio)
    {
      scale = 0.05f;
    }
    if (inventory_menu.item_slide < 0.0f)
    {
      if ((i + 1) < 5)
      {
        dy = inventory_menu.item_slide * (positions[i + 1] - positions[i]);
      }
      else
      {
        float back = -inventory_menu.item_slide;
        dx = back * (-0.15f);
        dy = back * (-0.07f);
        dz = back * 0.3f;
      }
      if (i == 2)
      {
        middle_scale = scale + ((scale - middle_scale) * ((-1.0f) - inventory_menu.item_slide));
        dx = inventory_menu.item_slide * (-0.042999998f);
      }
      if (i == 1)
      {
        dx = inventory_menu.item_slide * (-0.042999998f);
        scale = middle_scale - ((scale - middle_scale) * ((-1.0f) - inventory_menu.item_slide));
      }
    }
    else
      if (0.0f < inventory_menu.item_slide)
    {
      if ((i - 1) >= 0)
      {
        dy = inventory_menu.item_slide * (positions[i] - positions[i - 1]);
      }
      else
      {
        dy = inventory_menu.item_slide * 0.1f;
        dx = inventory_menu.item_slide * (-0.15f);
        dz = inventory_menu.item_slide * 0.3f;
      }
      centre = 2;
      if (i == centre)
      {
        dx = inventory_menu.item_slide * 0.042999998f;
        middle_scale = scale + ((middle_scale - scale) * (1.0f - inventory_menu.item_slide));
      }
      if (i == 3)
      {
        dx = inventory_menu.item_slide * 0.042999998f;
        scale = middle_scale - ((middle_scale - scale) * (1.0f - inventory_menu.item_slide));
      }
    }
    stack = (int *) (((char *) (&item->actor)) + 0x168);
    data[0] = dx + (-0.133f);
    data[1] = positions[i] - dy;
    data[2] = (-0.3f) - dz;
    data[4] = scale;
    if (i == 2)
    {
      data[4] = middle_scale;
      data[0] = (-0.09f) - dx;
    }
    data[5] = 0.0f;
    actor_send_message(&item->actor, 0, 0x24, (int) data, 0);
    if (i == 2)
    {
      sprintf(text, "%d", stack[5] + 1);
      font_current = 0;
      text_set_clip(10, 10, 438, 785);
      text_from_fb_x(217, 312);
      text_layout(text, 0, 0, 0, 0, 1.0f);
      text_from_fb_x(318, 157);
      text_layout(string_lookup(item_names, item->actor.type), 0, 0, 0, 0, 1.0f);
      inv_info_draw();
    }
  }

  if (((*((MenuView **) automap_show()))->page == 1) && (inventory_menu.part_kind[0] == 0x1c))
  {
    count--;
  }
  if (count < 4)
  {
    return;
  }
  if (inventory_menu.item_slide == 0.0f)
  {
    return;
  }
  {
    float t;
    float edge_scale = 0.0f;
    if (inventory_menu.item_slide < edge_scale)
    {
      item = inventory_item_at(rows[0]);
      t = 1.0f + inventory_menu.item_slide;
      dx = t * (-0.15f);
      dy = t * 0.1f;
      dz = t * 0.3f;
      edge_scale = -0.109f;
    }
    else
      if (edge_scale < inventory_menu.item_slide)
    {
      item = inventory_item_at(rows[6]);
      t = 1.0f - inventory_menu.item_slide;
      dx = t * (-0.15f);
      dy = t * (-0.07f);
      dz = t * 0.3f;
      edge_scale = 0.059f;
    }
    new_var = dx + (-0.133f);
    data[1] = edge_scale - dy;
    data[0] = new_var;
    data[2] = (-0.3f) - dz;
    {
      float two;
      float small;
      float ratio = item->actor.box_size_z / item->actor.height;
      two = 2.0f;
      small = 0.025f;
      if (two < ratio)
      {
        small = 0.05f;
        data[4] = small;
      }
      else
      {
        data[4] = small;
      }
    }
    data[5] = 0.0f;
    actor_send_message(&item->actor, 0, 0x24, (int) data, 0);
  }
}
