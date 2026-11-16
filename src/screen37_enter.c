/* screen37_enter 0x17b4d0: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * The message box's opening screen: unless its third argument is set, starts the screen tint (black_tint over 10
 * updates); starts menu model 0x143's clip, slow. */
#include "screen.h"
#include "message_box.h"

void screen37_enter(void)
{
    if (message_box.third == 0)
        game_over_set_state(black_tint[0], black_tint[1], black_tint[2], 10, black_tint[3], 0, 1);
    menu_models_start_clips(0x143, 0x143, 1);
}
