/* actor_by_decl_index 0x18df48: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * The actor made for declaration `index` of the level (-1 means the controlled actor). */
#include "actor_update.h"

Actor *actor_by_decl_index(int index)
{
    if (index == -1)
        return controlled_actor;
    return decl_actors[index];
}
