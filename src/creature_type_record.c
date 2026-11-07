/* creature_type_record 0x11e1f8: the record of a creature type in the
 * (type, record) table at 0x2b36e0, else the default record at 0x411ed0. */
#include "creature.h"

char *creature_type_record(int type)
{
    TypeEntry *e;

    if (creature_type_records[0].type == 0)
        return creature_default_type_record;
    for (e = creature_type_records; e->type != 0; e++)
        if (e->type == type)
            return (char *)e->value;
    return creature_default_type_record;
}
