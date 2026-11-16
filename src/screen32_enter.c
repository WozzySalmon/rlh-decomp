/* screen32_enter 0x169b00: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Sets flag 0x200000 on the controlled actor (verified: disassembly; meaning of the flag open). */
#include "screen.h"
#include "gameplay.h"

void screen32_enter(void)
{
    controlled_actor->flags |= 0x200000;
}
