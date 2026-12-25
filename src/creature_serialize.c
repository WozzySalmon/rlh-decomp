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
    buffer += serialize_u32(&creature->near_range, buffer, mode);
    buffer += serialize_u32(&creature->far_range, buffer, mode);
    buffer += serialize_u32(&creature->spawn_health, buffer, mode);
    buffer += serialize_u32(&creature->armor_value, buffer, mode);
    buffer += serialize_u32(&creature->max_health, buffer, mode);
    buffer += serialize_u32(&creature->route_index, buffer, mode);
    buffer += serialize_u32(&creature->route_mode, buffer, mode);
    buffer += serialize_u32(&creature->voice_line_0, buffer, mode);
    buffer += serialize_u32(&creature->voice_line_1, buffer, mode);
    buffer += serialize_u32(&creature->voice_line_2, buffer, mode);
    ar = creature->armor;
    ar->near_range = d[11];
    ar->far_range = d[12];
    ar->armor = (unsigned short)d[7];
    ar->max_health = (unsigned short)d[6];
    return buffer - start;
}
