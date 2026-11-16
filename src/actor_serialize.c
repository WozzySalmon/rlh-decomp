/* actor_serialize 0x1b45e8: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the parameter itself
 * walks the buffer (buffer += ...) with a separate char *start = buffer for the return, as fire_serialize does:
 * that keeps buffer's walk in its own register and start in a second copy, where a char *p local let GCC fold the
 * two into one register and lose a word).
 * Saves or loads an actor's kind and type words,
 * then its kind's own data through the kind record's hook. Returns the
 * bytes used. */
#include "save.h"

int actor_serialize(Actor *actor, char *buffer, int mode)
{
    char *start = buffer;

    buffer += serialize_u32(&actor->kind, buffer, mode);
    buffer += serialize_u32(&actor->type, buffer, mode);
    if (actor->kind_record->serialize)
        buffer += actor->kind_record->serialize(actor, mode, buffer);
    return buffer - start;
}
