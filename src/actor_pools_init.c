/* actor_pools_init 0x195598: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Static constructor (the port's notes): points the actor list head (0x410110) at the actor pool and the count
 * pointer (0x410148) at the pool's cursor word, spins two empty delay loops (50 and 600 turns; their role is open),
 * and constructs the actor pool on its first reference and then the body pool on its first (the last call is a
 * tail call) (verified from the disassembly). */
#include "pool.h"
#include "save.h"

OWN(0x410110, char actor_list_pool);             /* save.h names it; it holds a pointer to the actor pool */
OWN(0x410148, int *actor_list_count);
OWN(0x411460, int body_pool_refs);          /* pool.h names them */
OWN(0x411464, int actor_pool_refs);

void actor_pools_init(void)
{
    int i;
    int j;

    *(Pool **)&actor_list_pool = &actor_pool;
    actor_list_count = &actor_pool.next;
    for (i = 49; i != -1; i--);
    for (j = 599; j != -1; j--);
    if (++actor_pool_refs == 1)
        pool_construct(&actor_pool);
    if (++body_pool_refs == 1)
        pool_construct(&body_pool);
}
