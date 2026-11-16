/* tweaker_name_for_value 0x1e0c90: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * The text of the entry with the given value in name table `table` (0 to 7: anim, model, actor type, damage,
 * attack type, set, creature, attack names): the last matching entry wins, 0 when none or the table is above 7
 * (verified from the words; table roles inferred from the names). */
#include "creature.h"

const char *tweaker_name_for_value(int table, int value)
{
    const char *name;
    int i;

    if ((unsigned int)table > 7)
        return 0;
    name = 0;
    switch (table) {
    case 0:
        for (i = 0; i < 284; i++)
            if (tweaker_anim_names[i].value == value)
                name = tweaker_anim_names[i].name;
        break;
    case 1:
        for (i = 0; i < 668; i++)
            if (tweaker_model_names[i].value == value)
                name = tweaker_model_names[i].name;
        break;
    case 2:
        for (i = 0; i < 285; i++)
            if (actor_type_names[i].id == value)
                name = actor_type_names[i].name;
        break;
    case 4:
        for (i = 0; i < 15; i++)
            if (tweaker_damage_names[i].value == value)
                name = tweaker_damage_names[i].name;
        break;
    case 3:
        for (i = 0; i < 9; i++)
            if (i == value)
                name = tweaker_attack_type_names[i];
        break;
    case 5:
        for (i = 0; i < 9; i++)
            if (tweaker_set_names[i].value == value)
                name = tweaker_set_names[i].name;
        break;
    case 6:
        for (i = 0; i < 2; i++)
            if (tweaker_creature_names[i].value == value)
                name = tweaker_creature_names[i].name;
        break;
    case 7:
        for (i = 0; i < 22; i++)
            if (tweaker_attack_names[i].value == value)
                name = tweaker_attack_names[i].name;
        break;
    }
    return name;
}
