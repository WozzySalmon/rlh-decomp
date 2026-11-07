/* item_serialize 0x1275f8: saves or loads a pickup item's flag bits (mask 0x0d0fc8bd) and its
 * stack count (+0x17c); returns the bytes used. */
#include "item.h"

int item_serialize(Actor *actor, int mode, char *buffer)
{
    unsigned int bits = actor->flags & 0x0d0fc8bd;
    char *p = buffer;

    p += serialize_u32(&bits, p, mode);
    actor->flags = (actor->flags & 0xf2f03742) | bits;
    p += serialize_u32(&((Weapon *)actor)->stack_count, p, mode);
    return p - buffer;
}
