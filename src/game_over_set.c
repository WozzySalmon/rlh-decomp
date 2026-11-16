/* game_over_set 0x172ee0: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the file's own
 * gp-relative words are OWN lines (continue_open, continue_message_id, game_over_frames), game_over_flag stays a
 * plain AT).
 * Records a game-over request (flag, reason, frames); a nonzero flag also marks the continue screen open
 * (verified). */
#include "screen.h"

OWN(0x40fc50, int continue_open);
OWN(0x40fc88, int continue_message_id);
OWN(0x40fc8c, int game_over_frames);

void game_over_set(int flag, int reason, int frames)
{
    continue_message_id = reason; /* same word as game_over_reason in screen.h; the file's own name for it is the one the header gives the OWN */
    game_over_frames = frames;
    game_over_flag = flag;
    if (flag)
        continue_open = 1;
}
