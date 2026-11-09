/* egg_list_clear 0x12e4c0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Clears the egg spawners' state (verified): the 32 launch slots and the spawner count, launch count and manager
 * state words. */
#include "egg.h"

OWN(0x40f6d0, int egg_spawner_count);   /* spawners registered (egg_spawner_init) */
OWN(0x40f6d4, int egg_launch_count);    /* launch slots in use this run (egg_spawner_message) */
OWN(0x40f6d8, int egg_manager_state);   /* EGG_MANAGER_* */

void egg_list_clear(void)
{
    int i;

    for (i = 31; i >= 0; i--)
        egg_launch_table[i] = 0;
    egg_spawner_count = 0;
    egg_launch_count = 0;
    egg_manager_state = 0;
}
