/* automap_name_empty 0x1651f8: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * The lists' name compare: 1 when the record's name (its first word) equals `name` (the export's name says
 * "empty"; the code is strcmp(...) == 0 with the second argument passed through; verified). Also holds
 * automap_lock_compare 0x165218 (merged by the export), which this file does not replace. */
#include "automap.h"

int automap_name_empty(char **record, const char *name)
{
    return strcmp(*record, name) == 0;
}

/* automap_lock_compare 0x165218 (no export entry: in automap_name_empty's range): 1 when two lock records'
 * x (+0x00) and z (+0x08) are equal (verified from the words). */
int automap_lock_compare(void *a, void *b)
{
    return ((float *)a)[0] == ((float *)b)[0] && ((float *)a)[2] == ((float *)b)[2];
}
