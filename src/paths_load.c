/* paths_load 0x1cb780: byte for byte the original's (match_check.py: MATCH, 2026-11-22).
 *
 * The level's paths block (three offsets: tables 0, 1 and 2) is relocated: each offset becomes a pointer (base
 * added, zero kept), the pointers are stored (table 2 is path_nodes) and every table's entries (a count, then that
 * many offsets) become pointers likewise (verified from the words; the first two tables have no other user, roles
 * open). With no block the three pointers are cleared. */
#include "path.h"
#include "level_data.h"

/* Count followed by void-pointer entries (relocated in place from offsets). */
typedef struct PathOffsetTable {
    unsigned int count;
    void *entry[1];
} PathOffsetTable;

OWN(0x41058c, PathOffsetTable *path_table_0);   /* verified: only paths_load uses it */
OWN(0x410590, PathOffsetTable *path_table_1);   /* verified: only paths_load uses it */
OWN(0x410594, PathNodeTable *path_nodes);       /* path.h names it */

void paths_load(int paths, int count, void *base)
{
    int *block = (int *)paths;
    int bse = (int)base;
    unsigned int i;

    if (block == 0) {
        path_table_0 = 0;
        path_table_1 = 0;
        path_nodes = 0;
        return;
    }
    path_table_0 = block[0] ? (PathOffsetTable *)(block[0] + bse) : 0;
    path_table_1 = block[1] ? (PathOffsetTable *)(block[1] + bse) : 0;
    path_nodes = block[2] ? (PathNodeTable *)(block[2] + bse) : 0;

    if (path_table_0) {
        for (i = 0; i < path_table_0->count; i++)
            path_table_0->entry[i] = path_table_0->entry[i]
                ? (void *)((int)path_table_0->entry[i] + bse) : 0;
    }
    if (path_table_1) {
        for (i = 0; i < path_table_1->count; i++)
            path_table_1->entry[i] = path_table_1->entry[i]
                ? (void *)((int)path_table_1->entry[i] + bse) : 0;
    }
    if (path_nodes) {
        for (i = 0; i < path_nodes->count; i++)
            path_nodes->nodes[i] = path_nodes->nodes[i]
                ? (PathNode *)((int)path_nodes->nodes[i] + bse) : 0;
    }
}
