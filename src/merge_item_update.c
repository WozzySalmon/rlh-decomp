/* merge_item_update 0x129c48: the per-frame update of a merge item, which
 * is the plain item's (0x127178). */
#include "item.h"

void merge_item_update(Actor *actor)
{
    item_update(actor);
}
