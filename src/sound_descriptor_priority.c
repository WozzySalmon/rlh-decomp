/* sound_descriptor_priority 0x155fe8: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the ternary
 * return gives the original's nop in the beqz delay slot and the zero move in the return block's jr ra delay slot;
 * an if/return puts the move in the branch's delay slot).
 * The signed byte at +0x1c of a track descriptor
 * (its group), 0 when the descriptor's first halfword is 0 (verified). */
#include "sound.h"

int sound_descriptor_priority(void *track)
{
    return *(unsigned short *)track ? ((signed char *)track)[0x1c] : 0;
}
