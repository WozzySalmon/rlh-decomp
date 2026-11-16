/* creature_serialize 0x124fa0: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the kind's
 * record is read through an int pointer at actor+360 (d[11], d[12], (unsigned short)d[7], d[6]), the armour
 * pointer is a local, and the buffer pointer itself advances while its start is kept in a copy).
 * Saves or loads a creature: the actor base, then ten words
 * (+0x194, 0x198, 0x17c, 0x184, 0x180, 0x18c, 0x1f4, 0x210, 0x214, 0x218), then copies four of
 * them into the armour record. Returns the bytes used. */
#include "creature.h"
#include "gameplay.h"

int creature_serialize(Creature *creature, int mode, char *buffer)
{
    char *start = buffer;
    int *d = (int *)ACTOR_DATA(creature);
    ActorArmor *ar;

    buffer += serialize_actor_base((Actor *)creature, buffer, mode);
    buffer += serialize_u32(&creature->field_194, buffer, mode);
    buffer += serialize_u32(&creature->field_198, buffer, mode);
    buffer += serialize_u32(&creature->field_17c, buffer, mode);
    buffer += serialize_u32(&creature->field_184, buffer, mode);
    buffer += serialize_u32(&creature->field_180, buffer, mode);
    buffer += serialize_u32(&creature->field_18c, buffer, mode);
    buffer += serialize_u32(&creature->field_1f4, buffer, mode);
    buffer += serialize_u32(&creature->field_210, buffer, mode);
    buffer += serialize_u32(&creature->field_214, buffer, mode);
    buffer += serialize_u32(&creature->field_218, buffer, mode);
    ar = creature->armor;
    ar->field_14 = d[11];
    ar->field_1c = d[12];
    ar->armor = (unsigned short)d[7];
    ar->max_health = (unsigned short)d[6];
    return buffer - start;
}
