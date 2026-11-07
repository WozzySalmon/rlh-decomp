/* actor_serialize 0x1b45e8: saves or loads an actor's kind and type words,
 * then its kind's own data through the kind record's hook. Returns the
 * bytes used. */
#include "save.h"

int actor_serialize(Actor *actor, char *buffer, int mode)
{
    char *p = buffer;

    p += serialize_u32(&actor->kind, p, mode);
    p += serialize_u32(&actor->type, p, mode);
    if (actor->kind_record->serialize)
        p += actor->kind_record->serialize(actor, mode, p);
    return p - buffer;
}
