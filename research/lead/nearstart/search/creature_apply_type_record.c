/* creature_apply_type_record 0x11e180: UNCHECKED (match_check.py: NO MATCH, 15 words differ, ours 30 words,
 * original 30; the copies of the type record's fields are scheduled in another order and the armour word and a
 * float sit in other registers; 2026-11-20: was a forced match, its four register pins and two empty asms dropped
 * by the owner's rule of 2026-11-19). The forced match's notes: the record's +0x30 float is held in f1 across the
 * +0x2c load, the data reads use explicit temps, and two empty do/while blocks plus register pins give the
 * original's store order and registers.
 * Fills the creature's armour record
 * from a type record (words +0x04..+0x30) and the data block's words, and
 * sets its health from the data block's +0x14. */
#include "creature.h"

#define FIELD(p, type, offset) (*(type *)((char *)(p) + (offset)))

void creature_apply_type_record(Creature *creature, char *record, void *data)
{
    ActorArmor *a = creature->armor;
    char *new_var4;
    unsigned short new_var5;
    float t30;
    short t14;
    unsigned short tmax;
    float t20;
    unsigned short tarm;
    int t1c;
    unsigned short thp;

    a->field_04 = FIELD(record, float, 0x04);
    a->field_2c = FIELD(record, unsigned short, 0x2c);
    a->field_08 = FIELD(record, float, 0x08);
    new_var5 = FIELD(record, unsigned short, 0x24);
    a->field_18 = FIELD(record, int, 0x18);
    a->field_10 = FIELD(record, float, 0x10);
    a->field_24 = new_var5;
    t30 = FIELD(record, float, 0x30);
    t14 = FIELD(data, int, 0x2c);
    a->field_30 = t30;
    do {
        a->field_28 = FIELD(record, float, 0x28);
        new_var4 = (char *)data;
    } while (0);
    do { tmax = FIELD(new_var4, unsigned short, 0x18); } while (0);
    t20 = FIELD(new_var4, float, 0x20);
    a->max_health = tmax;
    tarm = FIELD(new_var4, unsigned short, 0x1c);
    a->field_14 = t14;
    a->armor = tarm;
    do {
        t1c = FIELD(new_var4, int, 0x30);
        a->field_20 = t20;
        a->field_1c = t1c;
    } while (0);
    thp = FIELD(new_var4, unsigned short, 0x14);
    creature->health = thp;
}
