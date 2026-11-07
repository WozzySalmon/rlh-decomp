/* health_item_init 0x126c40: health pickups start like any item. */
#include "item.h"

int health_item_init(Actor *actor)
{
    return item_init(actor);
}
