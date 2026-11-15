/* screen43_input: decomp-permuter's try (2026-11-15): 16 words differ from the original's, where src/screen43_input.c has 22.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void screen43_input(void)
{
  float new_var;
  int digit;
  int new_var2;
  int pressed;
  float timer;
  new_var = keypad.check_timer;
  timer = new_var;
  if (0.0f < timer)
  {
    timer = timer - 0.033333335f;
    keypad.check_timer = timer;
    if (!(timer <= 0.0f))
    {
      return;
    }
    if (keypad.entered != keypad.code)
    {
      keypad.check_timer = 0.0f;
      actor_send_message(keypad.target, 0, 105, 0, 0);
      keypad.entered = 0;
      ui_sound_play(0x15a);
      return;
    }
    keypad.solved = 1;
    screen_pop();
    return;
  }
  new_var2 = 0xf0;
  pressed = pad_pressed;
  if (pressed & 0x800)
  {
    keypad.solved = 0;
    screen_pop();
    return;
  }
  if (pressed & new_var2)
  {
    if (pressed & 0x10)
    {
      digit = 4;
    }
    else
      if (!(pressed & 0x20))
    {
      digit = (pressed & 0x80) ? (2) : (1);
    }
    else
    {
      digit = 3;
    }
    keypad.entered = (keypad.entered * 10) + digit;
    ui_sound_play(0x157);
    if (digit_count(keypad.entered) == digit_count(keypad.code))
    {
      keypad.check_timer = 0.5f;
    }
  }
  screen63_input();
}
