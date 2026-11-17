/* creature_apply_type_record 0x11e180: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since the record's +0x30 float is held in f1 across the +0x2c load, the data reads use explicit temps, and two empty do/while blocks plus register pins give the original's store order and registers).
 * Fills the creature's armour record
 * from a type record (words +0x04..+0x30) and the data block's words, and
 * sets its health from the data block's +0x14. */
#include "creature.h"

#define FIELD(p, type, offset) (*(type *)((char *)(p) + (offset)))

void creature_apply_type_record(Creature *creature, char *record, void *data)
{
    /* nudge: the original keeps the armour pointer in v1 */
    register ActorArmor *a asm("$3") = creature->armor;
    char *new_var4;
    unsigned short new_var5;
    /* nudge: the later record+0x30 load needs f1, not f0 */
    register float t30 asm("$f1");
    /* nudge: the original keeps the data+0x2c word in t0 until its store */
    register int t14 asm("$8");
    unsigned short tmax;
    float t20;
    /* nudge: the original keeps the armour word in a3 */
    register unsigned short tarm asm("$7");
    /* nudge: the original keeps the data+0x30 word in a1 */
    register int t1c asm("$5");
    /* nudge: the original keeps the health word in v0 */
    register unsigned short thp asm("$2");

    a->field_04 = FIELD(record, float, 0x04);
    a->field_2c = FIELD(record, unsigned short, 0x2c);
    a->field_08 = FIELD(record, float, 0x08);
    new_var5 = FIELD(record, unsigned short, 0x24);
    a->field_18 = FIELD(record, int, 0x18);
    a->field_10 = FIELD(record, float, 0x10);
    a->field_24 = new_var5;
    t30 = FIELD(record, float, 0x30);
    /* nudge: stop the +0x2c load being hoisted above the earlier stores */
    asm volatile("" ::: "memory");
    t14 = FIELD(data, int, 0x2c);
    a->field_30 = t30;
    /* nudge: this empty loop makes the scheduler region the original used */
    do {
        a->field_28 = FIELD(record, float, 0x28);
        new_var4 = (char *)data;
    } while (0);
    tmax = FIELD(new_var4, unsigned short, 0x18);
    t20 = FIELD(new_var4, float, 0x20);
    a->max_health = tmax;
    /* nudge: keep the +0x20 float load before the +0x18 short store */
    asm volatile("" ::: "memory");
    tarm = FIELD(new_var4, unsigned short, 0x1c);
    a->field_14 = t14;
    a->armor = tarm;
    /* nudge: this empty loop keeps the two stores in the original's order */
    do {
        t1c = FIELD(new_var4, int, 0x30);
        a->field_1c = t1c;
        a->field_20 = t20;
    } while (0);
    thp = FIELD(new_var4, unsigned short, 0x14);
    creature->health = thp;
}
