/* pause_poll 0x172b30: Select (pad bit 0x800) pauses: once the level has run
 * 31 updates, with the player shown and no fade running, it shows the pause
 * banner, pushes screen 2 and starts the black tint; the button is consumed
 * and 1 returned, else 0 (verified; roles inferred). */
#include "screen.h"
#include "state.h"
#include "gameplay.h"

int pause_poll(void)
{
    if (!(pad_pressed & 0x800))
        return 0;
    if (state_frame_counter < 31)
        return 0;
    if (controlled_actor->flags & 0x200000)
        return 0;
    if (!fade_idle())
        return 0;
    screen_request_push(&banner_panel, pause_banner_screen, 0, 1);
    screen_push_enter(2, 1);
    game_over_set_state(black_tint[0], black_tint[1], black_tint[2], 10, black_tint[3], 0, 1);
    pad_pressed &= ~0x800;
    return 1;
}
