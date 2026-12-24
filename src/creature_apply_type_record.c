/* creature_apply_type_record 0x11e180: byte for byte the original's (match_check.py: MATCH, 2026-12-24, since it
 * copies through the real field types, as npc_init_stats does: the shorts are the low halves of whole words).
 * Fills the creature's armour record from a type record (words +0x04..+0x30) and the data block's words, and sets
 * its health from the data block's +0x14. */
#include "creature.h"

/* The same copying as npc_init_stats's, with the creature's extra fields. */
void creature_apply_type_record(Creature *creature, char *record, void *data)
{
    ActorArmor *a = creature->armor;

    a->field_04 = ((ActorArmor *)record)->field_04;
    a->field_2c = ((ActorArmor *)record)->field_2c;
    a->field_18 = ((ActorArmor *)record)->field_18;
    a->field_08 = ((ActorArmor *)record)->field_08;
    a->field_10 = ((ActorArmor *)record)->field_10;
    a->field_30 = ((ActorArmor *)record)->field_30;
    a->field_24 = ((ActorArmor *)record)->field_24;
    a->field_28 = ((ActorArmor *)record)->field_28;
    a->max_health = DATA_OWNER(Creature, data)->field_180;
    a->armor = DATA_OWNER(Creature, data)->field_184;
    a->field_14 = DATA_OWNER(Creature, data)->field_194;
    a->field_1c = DATA_OWNER(Creature, data)->field_198;
    a->field_20 = DATA_OWNER(Creature, data)->sight;
    creature->health = DATA_OWNER(Creature, data)->field_17c;
}
