/* player_free 0x137208: Clears the talk record's active word (verified from the disassembly). */
#include "player.h"

void player_free(void)
{
    talk_active = 0;
}
