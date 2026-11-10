/* creature_ai_record 0x115ee0: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * The AI record of a creature type and model
 * group: the first row of the type whose group matches or is 0, else the
 * table's terminator row (verified). */
#include "creature.h"

AiRecord *creature_ai_record(int type, int group)
{
    AiRecord *row = creature_ai_table;

    for (; row->type != 0; row++)
        if (row->type == type && (row->group == group || row->group == 0))
            return row;
    return row;
}
