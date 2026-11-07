/* creature_pick_attack 0x115f28: a record of the table row for the type
 * and model group (the first row of the type whose group matches or is 0)
 * whose clip the group has registered: a one-record row's only record, else
 * one drawn with rand_short from those present (counted from the row's
 * last record); 0 for none. */
#include "creature.h"
#include "rand.h"

AttackRecord *creature_pick_attack(int type, AttackRow *table, int group)
{
    int present[20];
    int found = 0, n, i;
    AttackRow *row = table;
    AttackRecord *records;

    for (; row->type != 0; row++)
        if (row->type == type && (row->group == group || row->group == 0))
            break;
    if (row->type == 0)
        return 0;
    records = row->records;
    if (row->count == 1)
        return anim_clip_lookup(records->clip, group) ? records : 0;
    for (i = (int)row->count - 1; i != -1; i--) {
        if (anim_clip_lookup(records[i].clip, group))
            present[found++] = i;
    }
    if (found == 0)
        return 0;
    n = rand_short() % found;
    return &records[present[n]];
}
