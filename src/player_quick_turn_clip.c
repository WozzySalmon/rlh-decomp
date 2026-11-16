/* player_quick_turn_clip 0x138f78: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * The quick-turn clip: 27, or 28 armed (verified from the disassembly). */
#include "player.h"

int player_quick_turn_clip(Player *p)
{
    return player_clip_armed(p, 27, 28);
}
