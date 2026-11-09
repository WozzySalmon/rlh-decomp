/* screen46_input 0x17b930: UNCHECKED (match_check.py: NO MATCH, 57 words differ, ours 88 words, original 90; the body is the same instruction for instruction but the original keeps the prompt's hi-part (lui 0x42) in s0 and reads the pick (card_prompt_state.zero) off it while the other fields come off s1 = its full address, and the pad block is s2 hi + a transient addiu, so the saved registers and the offsets after the first branch shift; the pad read in the pick toggle is a 64-bit ld, the others lw). the memory-card prompt's input, by its style (card_prompt_state.style; verified from the words, button roles inferred):
 *   1  a message: button 0x40 pops the screen.
 *   3  two choices: buttons 0xa000 (left/right) toggle the pick (card_prompt_state.zero); button 0x40 confirms: pick 0 pops back to the screen below the stack position of the third field's screen (screen_pop_n), pick 1 pops and pushes the fourth field's screen; button 0x10 pops back like pick 0.
 *   4  a message: button 0x40 pops the screen; button 0x10 pops back to the third field's screen.
 * Then runs the controller-removed check (screen63_input). */
#include "screen.h"
#include "input.h"

void screen46_input(void)
{
    switch (card_prompt_state.style) {
    case 1:
        if (pad_pressed & 0x40)
            screen_pop();
        break;
    case 3: {
        PadPort *pad = pad_ports;

        if (*(long *)&pad->word_108 & 0xa000)
            card_prompt_state.zero ^= 1;
        if (pad->word_108 & 0x40) {
            if (card_prompt_state.zero != 0) {
                screen_pop();
                screen_push_enter(card_prompt_state.fourth, 1);
            } else {
                screen_pop_n(screen_stack_position_of(card_prompt_state.third) - 1);
            }
        }
        if (pad->word_108 & 0x10)
            screen_pop_n(screen_stack_position_of(card_prompt_state.third) - 1);
        break;
    }
    case 4:
        if (pad_ports[0].word_108 & 0x40)
            screen_pop();
        if (pad_ports[0].word_108 & 0x10)
            screen_pop_n(screen_stack_position_of(card_prompt_state.third) - 1);
        break;
    }
    screen63_input();
}
