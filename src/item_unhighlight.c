/* item_unhighlight 0x127168: Sets a pickup item's state to 2 (verified). */
#include "item.h"

void item_unhighlight(Actor *item)
{
    ACTOR_STATE(item) = 2;
}
