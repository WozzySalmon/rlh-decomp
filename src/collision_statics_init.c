/* collision_statics_init 0x1a9690: byte for byte the original's (match_check.py: MATCH, 2026-11-09).
 * Static constructor (the port's notes): two arrays of 300 objects whose constructors were emptied leave only their
 * counting loops (as anim_clip_statics_init); then it takes a reference on the body pool and constructs the pool on the
 * first one (verified from the words).
 * Its later loops are `goto` loops: the original keeps their -1 inside the loop, as a loop that loop.c never optimised does; a `for` loop's -1 is hoisted (lead, pass 2: the static-init family; why the original's later loops weren't optimised is open, likely the C++ static initialisers these were made from). */
#include "collision.h"
#include "pool.h"
OWN(0x411460, int body_pool_refs);    /* pool.h names it */

void collision_statics_init(void)
{
    int i;
    int j;

    for (i = 299; i != -1; i--)
        ;
    j = 299;
next_j:
    j--;
    if (j != -1)
        goto next_j;
    if (++body_pool_refs == 1)
        pool_construct(&body_pool);
}
