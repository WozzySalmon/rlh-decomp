/* tweaker_value_for_name 0x1e0e40: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * The value of the first entry whose name equals `name` (strcasecmp) in name table 0 to 7 (attack types: the
 * index), -1 when none or the table is above 7 (verified from the words; table roles inferred). */
#include "creature.h"
#include "system.h"

int tweaker_value_for_name(int table, const char *name)
{
    int i;

    switch (table) {
    case 0:
        for (i = 0; i < 284; i++)
            if (!strcasecmp(tweaker_anim_names[i].name, name))
                return tweaker_anim_names[i].value;
        return -1;
    case 1:
        for (i = 0; i < 668; i++)
            if (!strcasecmp(tweaker_model_names[i].name, name))
                return tweaker_model_names[i].value;
        return -1;
    case 2:
        for (i = 0; i < 285; i++)
            if (!strcasecmp(actor_type_names[i].name, name))
                return actor_type_names[i].id;
        return -1;
    case 4:
        for (i = 0; i < 15; i++)
            if (!strcasecmp(tweaker_damage_names[i].name, name))
                return tweaker_damage_names[i].value;
        return -1;
    case 3:
        for (i = 0; i < 9; i++)
            if (!strcasecmp(tweaker_attack_type_names[i], name))
                return i;
        return -1;
    case 5:
        for (i = 0; i < 9; i++)
            if (!strcasecmp(tweaker_set_names[i].name, name))
                return tweaker_set_names[i].value;
        return -1;
    case 6:
        for (i = 0; i < 2; i++)
            if (!strcasecmp(tweaker_creature_names[i].name, name))
                return tweaker_creature_names[i].value;
        return -1;
    case 7:
        for (i = 0; i < 22; i++)
            if (!strcasecmp(tweaker_attack_names[i].name, name))
                return tweaker_attack_names[i].value;
    }
    return -1;
}
