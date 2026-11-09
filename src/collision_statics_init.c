/* collision_statics_init 0x1a9690: UNCHECKED (match_check.py: NO MATCH, 20 words differ, ours 30 words, original 28; the original's second counting loop keeps its -1 limit inside the loop, after the decrement, and the first uses v0/v1 with the count in a0). 12 runs.
 * Static constructor (the port's notes): two arrays of 300 objects whose constructors were emptied leave only their counting loops (as
 * anim_clip_statics_init); then it takes a reference on the body pool and constructs the pool on the first one (verified from the words). */
#include "collision.h"
#include "pool.h"

OWN(0x411460, int body_pool_refs);    /* pool.h names it */

void collision_statics_init(void)
{
    int i;
    int j;

    for (i = 299; i != -1; i--)
        ;
    for (j = 299; j != -1; j--)
        ;
    if (++body_pool_refs == 1)
        pool_construct(&body_pool);
}
