/* screen02_input: the least of decomp-permuter's try that matches the original word for word (minimise.py), where src/screen02_input.c had 4 words differing.
 * Not a file for src/: the permuter's formatting, macros expanded, no comments. The change it shows is made in the src file
 * by hand (research/permuter/README.md). */
void screen02_input(void)
{
  int next_screen;
  int state = game_state;
  if (state != 0)
  {
    game_sub_mode = 2;
  }
  if (pad_ports[0].pressed & 0x1000)
  {
    MenuBlock *m = &menu_block;
    *((signed char *) (&m->bytes[4])) = (*((signed char *) (&m->bytes[4]))) + 1;
    if ((*((signed char *) (&m->bytes[4]))) == 3)
    {
      *((signed char *) (&m->bytes[4])) = 0;
    }
    if ((*((signed char *) (&m->bytes[4]))) == 6)
    {
      *((signed char *) (&m->bytes[4])) = 3;
    }
    skip_rows(state);
    ui_sound_play(0x158);
  }
  if (pad_ports[0].pressed & 0x4000)
  {
    MenuBlock *m = &menu_block;
    *((signed char *) (&m->bytes[4])) = (*((signed char *) (&m->bytes[4]))) - 1;
    if ((*((signed char *) (&menu_block.bytes[4]))) == 2)
    {
      *((signed char *) (&m->bytes[4])) = 5;
    }
    if ((*((signed char *) (&m->bytes[4]))) == (-1))
    {
      *((signed char *) (&m->bytes[4])) = 2;
    }
    skip_rows(game_state);
    ui_sound_play(0x158);
  }
  if (pad_ports[0].pressed & 0x8000)
  {
    MenuBlock *m = &menu_block;
    if ((*((signed char *) (&m->bytes[4]))) == 6)
    {
      *((signed char *) (&m->bytes[4])) = 0;
    }
    else
    {
      *((signed char *) (&m->bytes[4])) = (*((signed char *) (&m->bytes[4]))) - 3;
    }
    {
      MenuBlock *n = &menu_block;
      if ((*((signed char *) (&n->bytes[4]))) < 0)
      {
        *((signed char *) (&n->bytes[4])) = (*((signed char *) (&n->bytes[4]))) + 6;
      }
      skip_rows(game_state);
    }
    ui_sound_play(0x158);
  }
  if (pad_ports[0].pressed & 0x2000)
  {
    MenuBlock *m = &menu_block;
    if ((*((signed char *) (&m->bytes[4]))) == 6)
    {
      *((signed char *) (&m->bytes[4])) = 0;
    }
    else
    {
      *((signed char *) (&m->bytes[4])) = (*((signed char *) (&m->bytes[4]))) + 3;
    }
    {
      MenuBlock *n = &menu_block;
      if ((*((signed char *) (&n->bytes[4]))) >= 6)
      {
        *((signed char *) (&n->bytes[4])) = (*((signed char *) (&n->bytes[4]))) - 6;
      }
      skip_rows(game_state);
    }
    ui_sound_play(0x158);
  }
  if (((PadPortWide *) pad_ports)->pressed & 0x810)
  {
    MenuBlock *m = &menu_block;
    game_sub_mode = 0;
    sound_resume_all(1);
    screen_pop();
    ui_sound_play(0x15a);
    if (game_state != 0)
    {
      game_over_set_state(black_tint[0], black_tint[1], black_tint[2], 10, black_tint[3], 1, 0);
    }
  }
  if (!(pad_ports[0].pressed & 0x40))
  {
    return;
  }
  {
    MenuBlock *m = &menu_block;
    switch (*((signed char *) (&m->bytes[4])))
    {
      case 0:
        if (game_state == 0)
      {
        goto done;
      }
        next_screen = 0x30;
        goto enter;

      case 1:
      {
        MenuBlock *c = &menu_block;
        *((signed char *) (&c->bytes[6])) = 0;
        *((signed char *) (&c->bytes[4])) = 0;
        screen_push(0x27);
        next_screen = 0x3e;
        goto enter;
      }

      case 2:
 do { { MenuBlock *c = &menu_block; *((signed char *) (&c->bytes[4])) = (*((signed char *) (&c->bytes[6])) = 0); screen_push(0x28); next_screen = 0x3e; goto enter; } } while (0);

      case 3:
        next_screen = 6;
        goto enter;

      case 4:
        fade_slider_colour();
        next_screen = 4;
        goto enter;

      case 5:
        fade_slider_colour();
        next_screen = 3;
      {
        MenuBlock *c5 = &menu_block;
        c5->card_list.row = 0;
      }
        enter:
      screen_push_enter(next_screen, 1);

        break;

      case 6:
      {
        MenuBlock *c = &menu_block;
        *((signed char *) (&c->bytes[6])) = 0;
        *((signed char *) (&c->bytes[4])) = 0;
        screen_push_enter(5, 1);
        goto done;
      }

      default:
        game_sub_mode = 0;
        sound_resume_all(0);
        screen_pop();
        goto done;

    }

  }
  done:
  ui_sound_play(0x15a);

}
