/* inventory_is_storable 0x1b3e60: 1 if the actor's kind is one an inventory
 * holds (0x17, 0x1c-0x20, 0x32, 0x13; inferred). */
#include "inventory.h"

int inventory_is_storable(Actor *actor)
{
    switch (actor->kind) {
    case 0x1c: case 0x17: case 0x1d: case 0x1e: case 0x1f: case 0x20:
    case 0x32: case 0x13:
        return 1;
    }
    return 0;
}
