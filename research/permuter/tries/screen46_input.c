/* screen46_input: the least of decomp-permuter's try that matches the original word for word (minimise.py), where src/screen46_input.c had 57 words differing.
 * Not a file for src/: the permuter's formatting, macros expanded, no comments. The change it shows is made in the src file
 * by hand (research/permuter/README.md). */
void screen46_input(void)
{
  switch (card_prompt_state.style)
  {
    case 1:
      if (pad_pressed & 0x40)
    {
      screen_pop();
    }
      break;

    case 3:
    {
      PadPort *pad = pad_ports;
      if ((*((long *) (&pad->word_108))) & 0xa000)
      {
        card_prompt_state.zero ^= 1;
      }
      if (pad->word_108 & 0x40)
      {
        if (card_prompt_state.zero != 0)
        {
          screen_pop();
          screen_push_enter(card_prompt_state.fourth, 1);
        }
        else
        {
          screen_pop_n(screen_stack_position_of(card_prompt_state.third) - 1);
        }
      }
      if (pad_ports->word_108 & 0x10)
      {
        screen_pop_n(screen_stack_position_of(card_prompt_state.third) - 1);
      }
      break;
    }

    case 4:
      if (pad_ports[0].word_108 & 0x40)
    {
      screen_pop();
    }
      if (pad_ports[0].word_108 & 0x10)
    {
      screen_pop_n(screen_stack_position_of(card_prompt_state.third) - 1);
    }
      break;

  }

  screen63_input();
}
