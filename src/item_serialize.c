/* item_serialize 0x1275f8: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the change
 * decomp-permuter found (2026-11-13; research/permuter/tries/item_serialize.c)).
 * Saves or loads a pickup item's flag bits (mask 0x0d0fc8bd) and its
 * stack count (+0x17c); returns the bytes used. */
#include "item.h"

int item_serialize(Actor *actor, int mode, char *buffer)
{
    unsigned int bits = actor->flags & 0x0d0fc8bd;
    char *start;

    start = buffer;   /* nudge: buffer moves and the start is kept, not the other way round, as in the original */
    buffer += serialize_u32(&bits, buffer, mode);
    actor->flags = (actor->flags & 0xf2f03742) | bits;
    buffer += serialize_u32(&((Weapon *)actor)->stack_count, buffer, mode);
    return buffer - start;
}
