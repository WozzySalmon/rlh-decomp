/* screen36_input 0x17b368: byte for byte the original's (match_check.py: MATCH, 2026-11-12, pad_pressed is copied
 * into a signed int, as the original's sra).
 * The message box's input. Cross: while the text has a first character, sets the
 * box's +8 flag; otherwise records the button, starts the black tint in (unless the third argument is set)
 * and pops the screen. Then the controller check (verified). */
#include "screen.h"
#include "message_box.h"

void screen36_input(void)
{
    int pressed = pad_pressed;   /* int, as the original's sra (verified) */

    if (pressed & 0x40) {
        if (*(char *)message_box.first_copy != 0) {
            message_box.next_page = 1;
        } else {
            message_box.zero_54 = (pressed >> 6) & 1;   /* the box was closed with Cross (inferred; message_box_set clears it) */
            if (message_box.third == 0)
                game_over_set_state(black_tint[0], black_tint[1], black_tint[2], 10, black_tint[3], 1, 0);
            screen_pop();
        }
    }
    screen63_input();
}
