/* fx_static_find_instance 0x181790: byte for byte the original's (match_check.py: MATCH, 2026-12-24, since it is a
 * plain loop over the table, whose count is read from the word after it).
 * The registered growth-effect record whose key is the given atomic, or 0 (verified). */
#include "fx_static.h"

/* The table and its count after it, as one record. */
typedef struct FxStaticTable {
    FxStaticInstance entry[20];
    int count;
} FxStaticTable;
#define TABLE ((FxStaticTable *)fx_static_instances)

FxStaticInstance *fx_static_find_instance(void *key)
{
    int i;

    for (i = 0; i < TABLE->count; i++)
        if (TABLE->entry[i].key == key)
            return &TABLE->entry[i];
    return 0;
}
