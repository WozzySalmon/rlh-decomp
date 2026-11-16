/* creature_pick_attack 0x115f28: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the found
 * row's work sits inside the loop body (the sibling creature_attack_by_index's continue idiom), so its row loop
 * rotates, and i holds the row count from the start).
 * A record of the table row for the type
 * and model group (the first row of the type whose group matches or is 0)
 * whose clip the group has registered: a one-record row's only record, else
 * one drawn with rand_short from those present (counted from the row's
 * last record); 0 for none. */
#include "creature.h"
#include "rand.h"

AttackRecord *creature_pick_attack(int type, AttackRow *table, int group)
{
    int present[20];
    int found, n, i;
    AttackRow *row;

    for (row = table; row->type != 0; row++) {
        if (row->type != type)
            continue;
        if (row->group != group && row->group != 0)
            continue;
        i = row->count;
        if (i == 1) {
            if (anim_clip_lookup(row->records->clip, group) == 0)
                return 0;
            return row->records;
        }
        found = 0;
        for (i--; i != -1; i--) {
            if (anim_clip_lookup(row->records[i].clip, group))
                present[found++] = i;
        }
        if (found == 0)
            return 0;
        n = rand_short() % found;
        return &row->records[present[n]];
    }
    return 0;
}
