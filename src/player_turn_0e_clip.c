/* player_turn_0e_clip 0x138f58: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * The turn clip for fine-move state 0xe: clip 17, or 151 armed (verified from the disassembly; the caller is
 * player_fine_move's, inferred). */
#include "player.h"

int player_turn_0e_clip(Player *p)
{
    return player_clip_armed(p, 17, 151);
}
