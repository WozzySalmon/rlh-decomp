/* actors_free_all_and_player 0x18b108: Frees every actor, then clears the controlled-actor pointer (verified from the
 * disassembly). */
#include "gameplay.h"
#include "actor_create.h"

void actors_free_all_and_player(void)
{
    actors_free_all();
    controlled_actor = 0;
}
