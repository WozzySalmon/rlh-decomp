/* creature_type_table_find 0x116328: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * The value of the creature's type in
 * a (type, value) table, else the terminator's value. */
#include "creature.h"

int creature_type_table_find(Creature *creature, TypeEntry *table)
{
    TypeEntry *e = table;

    for (; e->type != 0 && e->type != creature->type; e++)
        ;
    return e->value;
}
