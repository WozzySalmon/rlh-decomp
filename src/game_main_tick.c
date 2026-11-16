/* game_main_tick 0x1adec8: UNCHECKED (match_check.py: NO MATCH, 23 words differ, ours 52 words, original 50; the
 * original builds the first condition with a movz after a beq that skips straight past; the `&` form here gives
 * the movz but loads game_sub_mode absolutely where the original reads it gp-relative in a branch delay slot, and
 * `&&` keeps the branch but drops the movz).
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
    if (sound_get_error_class() != 1 & ((unsigned)(game_sub_mode + 1) < 2))
        screen_push_enter(0x40, 1);
    level_change();
    if (!cutscene_voice_blocked || (level_update_counter & 7) == 0)
        frame_draw_world();
    if (screenshot_requested) {
        frame_draw_world();
        frame_draw_world();
        frame_draw_world();
        screenshot_capture_and_save();
        screenshot_requested = 0;
    }
    if (pad_check_hold) {
        movie_play(movie_names[pad_check_hold], 1);
        pad_check_hold = 0;
    }
    return 1;
}
