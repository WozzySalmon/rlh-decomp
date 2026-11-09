/* item_unhighlight 0x127168: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Sets a pickup item's state to 2 (verified). */
#include "item.h"

void item_unhighlight(Actor *item)
{
    ACTOR_STATE(item) = 2;
}
