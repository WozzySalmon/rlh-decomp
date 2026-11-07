/* creature_serialize 0x124fa0: saves or loads a creature: the actor base, then ten words
 * (+0x194, 0x198, 0x17c, 0x184, 0x180, 0x18c, 0x1f4, 0x210, 0x214, 0x218), then copies four of
 * them into the armour record. Returns the bytes used. */
#include "creature.h"
#include "gameplay.h"

int creature_serialize(Creature *creature, int mode, char *buffer)
{
    char *p = buffer;

    p += serialize_actor_base((Actor *)creature, p, mode);
    p += serialize_u32(&creature->field_194, p, mode);
    p += serialize_u32(&creature->field_198, p, mode);
    p += serialize_u32(&creature->field_17c, p, mode);
    p += serialize_u32(&creature->field_184, p, mode);
    p += serialize_u32(&creature->field_180, p, mode);
    p += serialize_u32(&creature->field_18c, p, mode);
    p += serialize_u32(&creature->field_1f4, p, mode);
    p += serialize_u32(&creature->field_210, p, mode);
    p += serialize_u32(&creature->field_214, p, mode);
    p += serialize_u32(&creature->field_218, p, mode);
    creature->armor->field_14 = creature->field_194;
    creature->armor->field_1c = creature->field_198;
    creature->armor->armor = (unsigned short)creature->field_184;
    creature->armor->max_health = (unsigned short)creature->field_180;
    return p - buffer;
}
