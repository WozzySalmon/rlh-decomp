/* gamestate4a_cb1 0x100168: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the stage-1 branch
 * calls intro_skip (the original tail-jumps to it) and the switch writes its empty cases 0-2 out, which is what
 * makes the jump table).
 * The intro's update: sets the stage's timing, and when its time is up (or skipped
 * with pad bit 0x40 after the skip time) moves to the next stage, starting the movies of stages 4 and 6. */
#include "intro.h"

void gamestate4a_cb1(void)
{
    int stage = intro_stage;
    int next;

    intro_stage_seconds = 5;
    intro_skip_seconds = 0;
    if (stage == 5) {
        intro_skip_seconds = stage;
        intro_stage_seconds = 10;
    }
    if (stage == 4) {
        intro_stage_seconds = 0;
        intro_skip_seconds = 0;
    }
    if (!intro_enabled)
        return;
    if (stage == 1) {
        intro_stage = 2;
        intro_skip();
        return;
    }
    if (!(state_frame_counter < intro_stage_seconds * 30)) {
        /* time is up */
    } else {
        if (state_frame_counter < intro_skip_seconds * 30)
            return;
        if (!(pad_pressed & 0x40))
            return;
    }
    next = stage + 1;
    state_frame_counter = 0;
    intro_stage = next;
    if ((unsigned int)next >= 7)
        return;
    switch (next) {
    case 0:
    case 1:
    case 2:
        break;
    case 3:
        intro_image = 2;
        break;
    case 4:
        movie_play(intro_movie_a, 1);
        intro_image = 6;
        break;
    case 5:
        intro_image = 6;
        break;
    case 6:
        movie_play(intro_movie_b, 1);
        level_requested = 0;
        intro_image = 0;
        break;
    }
}
