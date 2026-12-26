/* item_highlight 0x127158: Sets a pickup item's state to 1 (verified). */
#include "item.h"

void item_highlight(Actor *item)
{
    ACTOR_STATE(item) = 1;
}
