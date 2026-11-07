/* creature_apply_type_record 0x11e180: fills the creature's armour record
 * from a type record (words +0x04..+0x30) and the data block's words, and
 * sets its health from the data block's +0x14. */
#include "creature.h"

#define FIELD(p, type, offset) (*(type *)((char *)(p) + (offset)))

void creature_apply_type_record(Creature *creature, char *record, void *data)
{
    ActorArmor *a = creature->armor;

    a->field_04 = FIELD(record, float, 0x04);
    a->field_2c = FIELD(record, unsigned short, 0x2c);
    a->field_08 = FIELD(record, float, 0x08);
    a->field_18 = FIELD(record, int, 0x18);
    a->field_10 = FIELD(record, float, 0x10);
    a->field_24 = FIELD(record, unsigned short, 0x24);
    a->field_30 = FIELD(record, float, 0x30);
    a->field_28 = FIELD(record, float, 0x28);
    a->max_health = FIELD(data, unsigned short, 0x18);
    a->field_14 = FIELD(data, int, 0x2c);
    a->armor = FIELD(data, unsigned short, 0x1c);
    a->field_20 = FIELD(data, float, 0x20);
    a->field_1c = FIELD(data, int, 0x30);
    creature->health = FIELD(data, unsigned short, 0x14);
}
