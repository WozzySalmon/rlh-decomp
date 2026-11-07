/* pad_clear_button_state 0x1ab520: resets a port's button history: held and pressed words 0, the previous masks 0xffff (verified). */
#include "input.h"

void pad_clear_button_state(int port)
{
    PadPort *p = &pad_ports[port];

    p->word_114 = 0xffff;
    p->word_10c = 0;
    p->buttons_prev = 0xffff;
    p->buttons = 0;
    p->word_110 = 0;
    p->word_108 = 0;
}
