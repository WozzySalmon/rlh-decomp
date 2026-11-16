/* player_walk_back_clip 0x138ec8: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * The walk-backwards clip: 0x2b (0x9d armed). */
#include "player.h"

int player_walk_back_clip(Player *p)
{
    return player_clip_armed(p, 0x2b, 0x9d);
}
