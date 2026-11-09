/* egg_spawner_pick 0x12dfe0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Picks a random registered egg spawner that is not yet in use (verified: disassembly): gathers the indices of the
 * unused ones among the egg_spawner_count registered, then returns one chosen with rand_short, or -1 when none. */
#include "egg.h"
#include "rand.h"

OWN(0x40f6d0, int egg_spawner_count);   /* spawners registered (egg_spawner_init) */

int egg_spawner_pick(void)
{
    int free_list[32];
    int count = 0;
    int i;

    for (i = 0; i < egg_spawner_count; i++) {
        if (egg_spawner_table[i].used == 0)
            free_list[count++] = i;
    }
    if (count == 0)
        return -1;
    return free_list[rand_short() % count];
}
