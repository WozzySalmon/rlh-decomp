/* health_item_update 0x126bc8: health pickups update like any item (the shared empty update). */
#include "item.h"

void health_item_update(Actor *actor)
{
    item_update(actor);
}
