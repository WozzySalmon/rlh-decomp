/* game_over_set 0x172ee0: Records a game-over request (flag, reason, frames); a nonzero flag also marks the continue
 * screen open (verified).
 * Written this way to match: the file's own gp-relative words are OWN lines (continue_open, continue_message_id,
 * game_over_frames), game_over_flag stays a plain AT. */
#include "screen.h"

OWN(0x40fc50, int continue_open);
OWN(0x40fc88, int continue_message_id);
OWN(0x40fc8c, int game_over_frames);

void game_over_set(int flag, int reason, int frames)
{
    continue_message_id = reason;
    game_over_frames = frames;
    game_over_flag = flag;
    if (flag)
        continue_open = 1;
}
