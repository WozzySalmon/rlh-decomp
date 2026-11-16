/* actors_serialize 0x193220: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the parameter
 * itself is the running pointer (a local saves the start), and each loop declares its own actor, which puts the
 * pointer in s0 and the actor in s1).
 * Saves or loads (mode bit 2) every declared
 * actor's id word (+0x28), +0x2a4, tint (+0x2a8) and +0x2ac, then each
 * one's class serializer (the class record at +0x164, slot +0x30); returns
 * the bytes used (verified). */
#include "path.h"

typedef int (*ClassSerialize)(Actor *, int, char *);

int actors_serialize(int mode, char *buffer)
{
    char *start = buffer;
    unsigned int i;
    ClassSerialize serialize;

    for (i = 0; i < actor_decl_count; i++) {
        Actor *actor = actor_by_decl_index(i);
        if (actor) {
            buffer += serialize_u32(&OFS(actor, int, 0x28), buffer, mode);
            buffer += serialize_u32(&OFS(actor, int, 0x2a4), buffer, mode);
            buffer += serialize_u32(&OFS(actor, int, 0x2a8), buffer, mode);
            buffer += serialize_u32(&OFS(actor, int, 0x2ac), buffer, mode);
        }
    }
    for (i = 0; i < actor_decl_count; i++) {
        Actor *actor = actor_by_decl_index(i);
        if (actor) {
            serialize = OFS(OFS(actor, char *, 0x164), ClassSerialize, 0x30);
            if (serialize)
                buffer += serialize(actor, mode, buffer);
        }
    }
    return buffer - start;
}
