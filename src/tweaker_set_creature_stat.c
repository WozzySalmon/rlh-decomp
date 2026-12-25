/* tweaker_set_creature_stat 0x115b70: byte for byte the original's (match_check.py: MATCH, 2026-11-25).
 * The debug tweaker's command to change creature stats (inferred: roles; verified: the branches). For each entry
 * of the command (negative stat: skipped): stats 0..2 look up the attack table the entry names
 * (creature_attack_tables; an index above 8 or an empty slot ends the command with 1), find the rows of the
 * command's creature type and model group, and in every attack record of such a row whose clip is the entry's key
 * set one word: stat 0 word +0x18 (int), 1 word +0x08 (float), 2 word +0x14 (int), to the entry's value; no record
 * found prints an error naming the entry. Stat 3 sets the factor of the command's model group in
 * creature_damage_factors (to the entry's key word as a float), or prints an error. Returns 0. The case 0..2 body
 * has no break: the original's found check jumps to the damage-factor code too (verified from the words: 0x115d3c
 * `bne t3,zero,0x115dd8` lands on the same block as the fallthrough after the error prints), so a stat 0..2
 * command also sets a factor when one is found. Both TweakerCommand.type and TweakerEntry.stat are enums in
 * creature.h so the int stores inside the record loop do not alias them. */
#include "creature.h"
#include "system.h"

int tweaker_set_creature_stat(TweakerCommand *command)
{
    int i;

    for (i = 0; i < command->count; i++) {
        TweakerEntry *entry = &command->entries[i];

        if (entry->stat < 0)
            continue;
        switch (entry->stat) {
        case TWEAKER_STAT_DAMAGE:
        case TWEAKER_STAT_FLOAT_08:
        case TWEAKER_STAT_KIND: {
            AttackRow *rows;
            int found;
            int r;

            if ((unsigned int)entry->table > 8)
                return 1;
            rows = creature_attack_tables[entry->table];
            if (rows == 0)
                return 1;
            found = 0;
            for (r = 0; rows[r].type != 0; r++) {
                if (rows[r].type == command->type && rows[r].group == command->group) {
                    unsigned int n;

                    for (n = 0; n < rows[r].count; n++) {
                        if (rows[r].records[n].clip == entry->key) {
                            found = 1;
                            switch (entry->stat) {
                            case TWEAKER_STAT_DAMAGE:
                                rows[r].records[n].damage = entry->value;
                                break;
                            case TWEAKER_STAT_FLOAT_08:
                                rows[r].records[n].stat_08 = *(float *)&entry->value;
                                break;
                            case TWEAKER_STAT_KIND:
                                rows[r].records[n].hit_type = entry->value;
                                break;
                            }
                        }
                    }
                }
            }
            if (!found) {
                debug_printf(
                    "[TweakerSetCreatureStat]\tERROR : Unable to locate game assets associated with command %s!\n",
                    tweaker_name_for_value(5, entry->stat));
                debug_printf("[TweakerSetCreatureStat]\tERROR : \n");
                debug_printf("[TweakerSetCreatureStat]\tERROR : Template Type = %s\n",
                             tweaker_name_for_value(2, command->type));
                debug_printf("[TweakerSetCreatureStat]\tERROR : Model         = %s\n",
                             tweaker_name_for_value(1, command->group));
                debug_printf("[TweakerSetCreatureStat]\tERROR : Animation     = %s\n",
                             tweaker_name_for_value(0, entry->key));
                debug_printf("[TweakerSetCreatureStat]\tERROR : Attack Type   = %s\n",
                             tweaker_name_for_value(3, entry->table));
            }
        }
        case TWEAKER_STAT_DAMAGE_FACTOR: {
            int r;

            r = 0;
            while (creature_damage_factors[r].key != 0) {
                if (creature_damage_factors[r].key == command->group)
                    break;
                r++;
            }
            if (creature_damage_factors[r].key != 0) {
                creature_damage_factors[r].factor = *(float *)&entry->key;
            } else {
                debug_printf(
                    "[TweakerSetCreatureStat]\tERROR : Unable to locate game assets associated with command %s!\n",
                    tweaker_name_for_value(5, entry->stat));
                debug_printf("[TweakerSetCreatureStat]\tERROR : \n");
                debug_printf("[TweakerSetCreatureStat]\tERROR : Template Type = %s\n",
                             tweaker_name_for_value(2, command->type));
                debug_printf("[TweakerSetCreatureStat]\tERROR : Model         = %s\n",
                             tweaker_name_for_value(1, command->group));
            }
            break;
        }
        }
    }
    return 0;
}
