/* game_over_set 0x172ee0: records a game-over request (flag, reason, frames); a nonzero flag also marks the continue screen open (verified). */
#include "screen.h"

void game_over_set(int flag, int reason, int frames)
{
    game_over_reason = reason;
    game_over_frames = frames;
    game_over_flag = flag;
    if (flag)
        continue_open = 1;
}
