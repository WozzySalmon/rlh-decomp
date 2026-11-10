/* player_clip_armed 0x138e50: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * `clip`, or `armed_clip` when the player's
 * armed flag (+0x208) is set. */
#include "player.h"

int player_clip_armed(Player *p, int clip, int armed_clip)
{
    return p->armed ? armed_clip : clip;
}
