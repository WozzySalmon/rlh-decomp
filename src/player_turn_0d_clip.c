/* player_turn_0d_clip 0x138f38: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * The turn clip for fine-move state 0xd: clip 18, or 150 armed (verified from the disassembly; the caller is
 * player_fine_move's, inferred). */
#include "player.h"

int player_turn_0d_clip(Player *p)
{
    return player_clip_armed(p, 18, 150);
}
