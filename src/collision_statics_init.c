/* collision_statics_init 0x1a9690: byte for byte the original's (match_check.py: MATCH, 2026-11-09, since the
 * second counting loop stays a `goto` loop: the original loads its -1 inside the loop body on every pass).
 * Static constructor (the port's notes): two arrays of 300 objects whose constructors were emptied leave only
 * their counting loops (as anim_clip_statics_init); then it takes a reference on the body pool and constructs the
 * pool on the first one (verified from the words).
 * The second loop is a `goto` loop because its -1 is loaded inside the loop (verified in the words): every plain-C
 * form (`for`, `do`/`while`, `while (--j != -1)`) hoists that -1 above the loop and shares it with the first
 * loop's, which moves 20 words (checked 2026-11-16). Why the original's loop was not optimised is open; the C++
 * static initialisers these were made from are the likely reason. */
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
