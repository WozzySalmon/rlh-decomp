/* pad_clear_button_state 0x1ab520: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since three of
 * the stores in a block of their own (decomp-permuter, 2026-11-13)).
 * Resets a port's button history: held and pressed words 0, the previous masks 0xffff (verified). */
#include "input.h"

void pad_clear_button_state(int port)
{
    PadPort *p = &pad_ports[port];

    p->word_114 = 0xffff;
    p->word_10c = 0;
    do {   /* nudge: a block of its own keeps the original's store order */
        p->buttons_prev = 0xffff;
        p->buttons = 0;
        p->word_110 = 0;
    } while (0);
    p->word_108 = 0;
}
