/* automap_name_empty 0x1651f8: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * The lists' name compare: 1 when the record's name (its first word) equals `name` (the export's name says
 * "empty"; the code is strcmp(...) == 0 with the second argument passed through; verified). Also holds
 * automap_lock_compare 0x165218 (merged by the export), which this file does not replace. */
#include "automap.h"

int automap_name_empty(char **record, const char *name)
{
    return strcmp(*record, name) == 0;
}
