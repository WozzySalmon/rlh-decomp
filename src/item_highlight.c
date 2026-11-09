/* item_highlight 0x127158: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Sets a pickup item's state to 1 (verified). */
#include "item.h"

void item_highlight(Actor *item)
{
    ACTOR_STATE(item) = 1;
}
