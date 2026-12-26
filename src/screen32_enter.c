/* screen32_enter 0x169b00: Sets flag 0x200000 on the controlled actor (verified: disassembly; meaning of the flag
 * open). */
#include "screen.h"
#include "gameplay.h"

void screen32_enter(void)
{
    controlled_actor->flags |= 0x200000;
}
