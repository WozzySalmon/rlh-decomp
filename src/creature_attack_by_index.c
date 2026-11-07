/* creature_attack_by_index 0x116080: record `index` of the table row for
 * the type and model group; an index past the row's end gives the row's
 * first record (verified); 0 when the type has no row. */
#include "creature.h"

AttackRecord *creature_attack_by_index(int type, AttackRow *table, int group, unsigned int index)
{
    AttackRow *row = table;

    for (; row->type != 0; row++)
        if (row->type == type && (row->group == group || row->group == 0))
            return index < row->count ? &row->records[index] : row->records;
    return 0;
}
