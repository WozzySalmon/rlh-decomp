/* creature_attack_by_index 0x116080: byte for byte the original's (match_check.py: MATCH, 2026-11-12, two plain
 * ifs with two returns in the loop body: GCC 2.9 if-converted the conditional expression into sltu/mult/addu).
 * Record `index` of the table row for
 * the type and model group; an index past the row's end gives the row's
 * first record (verified); 0 when the type has no row. */
#include "creature.h"

AttackRecord *creature_attack_by_index(int type, AttackRow *table, int group, unsigned int index)
{
    AttackRow *row;

    for (row = table; row->type != 0; row++) {
        if (row->type != type)
            continue;
        if (row->group != group && row->group != 0)
            continue;
        if (index < row->count)
            return &row->records[index];
        return row->records;
    }
    return 0;
}
