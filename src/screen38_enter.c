/* screen38_enter 0x17b588: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Unless the message box's third field is set, starts the screen tint (black_tint over 10 updates, hold 1); then
 * starts menu model 0x143's clip (verified from the words). */
#include "screen.h"
#include "message_box.h"

void screen38_enter(void)
{
    if (message_box.third == 0)
        game_over_set_state(black_tint[0], black_tint[1], black_tint[2], 10, black_tint[3], 1, 0);
    menu_models_start_clips(0x143, 0x143, 0);
}
