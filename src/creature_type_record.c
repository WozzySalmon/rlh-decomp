/* creature_type_record 0x11e1f8: The record of a creature type in the (type, record) table at 0x2b36e0, else the
 * default record at 0x411ed0.
 * Written this way to match: the loop is inside the first-record test, so the default return is one shared block after
 * it. */
#include "creature.h"

char *creature_type_record(int type)
{
    TypeEntry *e = creature_type_records;

    if (e->type != 0)
        for (; e->type != 0; e++)
            if (e->type == type)
                return (char *)e->value;
    return creature_default_type_record;
}
