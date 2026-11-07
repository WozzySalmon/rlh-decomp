/* actors_serialize 0x193220: saves or loads (mode bit 2) every declared
 * actor's id word (+0x28), +0x2a4, tint (+0x2a8) and +0x2ac, then each
 * one's class serializer (the class record at +0x164, slot +0x30); returns
 * the bytes used (verified). */
#include "path.h"

typedef int (*ClassSerialize)(Actor *, int, char *);

int actors_serialize(int mode, char *buffer)
{
    char *p = buffer;
    unsigned int i;
    Actor *actor;
    ClassSerialize serialize;

    for (i = 0; i < actor_decl_count; i++) {
        actor = actor_by_decl_index(i);
        if (actor) {
            p += serialize_u32(&OFS(actor, int, 0x28), p, mode);
            p += serialize_u32(&OFS(actor, int, 0x2a4), p, mode);
            p += serialize_u32(&OFS(actor, int, 0x2a8), p, mode);
            p += serialize_u32(&OFS(actor, int, 0x2ac), p, mode);
        }
    }
    for (i = 0; i < actor_decl_count; i++) {
        actor = actor_by_decl_index(i);
        if (actor) {
            serialize = OFS(OFS(actor, char *, 0x164), ClassSerialize, 0x30);
            if (serialize)
                p += serialize(actor, mode, p);
        }
    }
    return p - buffer;
}
