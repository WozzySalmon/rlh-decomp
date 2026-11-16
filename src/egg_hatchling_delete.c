/* egg_hatchling_delete 0x12e578: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * A hatchling's removal: one fewer hatchling, then the saved callback runs. */
#include "egg.h"

void egg_hatchling_delete(Actor *hatchling)
{
    egg_hatchling_count = egg_hatchling_count - 1;
    egg_hatchling_callback(hatchling);
}
