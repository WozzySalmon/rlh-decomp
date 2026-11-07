/* player_walk_back_clip 0x138ec8: the walk-backwards clip: 0x2b (0x9d armed). */
#include "player.h"

int player_walk_back_clip(Player *p)
{
    return player_clip_armed(p, 0x2b, 0x9d);
}
