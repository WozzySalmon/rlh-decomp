/* paths_load 0x1cb780: UNCHECKED (match_check.py: NO MATCH, 69 words differ, ours 77 words, original 78; the same
 * instructions in another allocation and order: the original loads the block's words in the order 2, 0, 1, keeps
 * the base in t0 and re-reads each table pointer from a copy inside its loop).
 * the level's paths block (three offsets: tables 0, 1 and 2) is relocated: each offset becomes a pointer (base
 * added, zero kept), the pointers are stored (table 2 is path_nodes) and every table's entries (a count, then that
 * many offsets) become pointers likewise (verified from the words; the first two tables have no other user, roles
 * open). With no block the three pointers are cleared. */
#include "path.h"
#include "level_data.h"

typedef struct PathOffsetTable {
    unsigned int count;
    int entry[1];
} PathOffsetTable;

OWN(0x41058c, PathOffsetTable *path_table_0);   /* verified: only paths_load uses it */
OWN(0x410590, PathOffsetTable *path_table_1);   /* verified: only paths_load uses it */
OWN(0x410594, PathNodeTable *path_nodes);   /* path.h names it */

static inline void table_relocate(PathOffsetTable *table, int base)
{
    unsigned int i;
    int *slot;

    if (table && table->count)
        for (i = 0; i < table->count; i++) {
            slot = &table->entry[i];
            *slot = *slot ? *slot + base : 0;
        }
}

void paths_load(int paths, int count, void *base)
{
    int *block;
    PathOffsetTable *table0;
    PathOffsetTable *table1;
    PathOffsetTable *table2;

    block = (int *)paths;
    if (block == 0) {
        path_table_0 = 0;
        path_table_1 = 0;
        path_nodes = 0;
        return;
    }
    table2 = 0;
    if (block[2])
        table2 = (PathOffsetTable *)(block[2] + (int)base);
    table0 = block[0] ? (PathOffsetTable *)(block[0] + (int)base) : 0;
    table1 = 0;
    if (block[1])
        table1 = (PathOffsetTable *)(block[1] + (int)base);
    path_table_0 = table0;
    path_nodes = (PathNodeTable *)table2;
    path_table_1 = table1;
    table_relocate(table0, (int)base);
    table_relocate(table1, (int)base);
    table_relocate(table2, (int)base);
}
