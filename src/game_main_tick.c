/* game_main_tick 0x1adec8: byte for byte the original's (match_check.py: MATCH, 2026-11-16, since the error test
 * is a goto chain
 * with ok set after the call, the range test in a local in_range and ok = ok && in_range give the original's
 * li v1,1 / beq / sltiu / movz, and clearing screenshot_requested before the capture puts its store in the
 * call's delay slot).
 * One pass of the game's main loop (verified from the words): pushes screen 0x40 when the sound system reports an error and the sub-mode is 0 or -1,
 * runs level_change, draws the world once (or, when cutscene_voice_blocked is set, every eighth update), takes a pending screenshot (three more world draws,
 * then screenshot_capture_and_save), plays a queued movie by its index in movie_names; always returns 1. The roles of the two OWN words are open. */
#include "level.h"
#include "screen.h"
#include "sound.h"
#include "screenshot.h"
#include "script_actions.h"
#include "timer.h"

OWN(0x4102f8, int cutscene_voice_blocked);
OWN(0x410304, int pad_check_hold);

int game_main_tick(void)
{
    int ok;
    int in_range;

    if (sound_get_error_class() == 1)
        goto skip;
    ok = 1;
    in_range = (unsigned)(game_sub_mode + 1) < 2;
    ok = ok && in_range;
    if (!ok)
        goto skip;
    screen_push_enter(0x40, 1);
skip:

    level_change();
    if (!cutscene_voice_blocked || (level_update_counter & 7) == 0)
        frame_draw_world();
    if (screenshot_requested) {
        frame_draw_world();
        frame_draw_world();
        frame_draw_world();
        screenshot_requested = 0;
        screenshot_capture_and_save();
    }
    if (pad_check_hold) {
        movie_play(movie_names[pad_check_hold], 1);
        pad_check_hold = 0;
    }
    return 1;
}
