/* special_item_init 0x141e50: the special items start as plain items do. */
#include "item.h"

int special_item_init(Actor *actor)
{
    return item_init(actor);
}
