/* paths_load 0x1cb780: UNCHECKED (match_check.py: NO MATCH, 68 words differ, ours 77 words, original 78; without
 * the pins and the ordering asms the table pointers, the counters and the block words take other registers and
 * their loads come in another order (first at +0x8); 2026-11-20: was a forced match, its six register pins, 15
 * empty asms and volatile local dropped by the owner's rule of 2026-11-19). The forced match's notes: a memory
 * fence in the head puts the table-2 and table-0 conditionals in the original order; tying the table-0 pointer
 * copy both before that fence and just before the first loop, and tying each guard's table pointer with the loop
 * table as an input, gives the original's a3-based guards and daddu t1 copy.
 * The level's paths block (three offsets: tables 0, 1 and 2) is relocated: each offset becomes a pointer (base
 * added, zero kept), the pointers are stored (table 2 is path_nodes) and every table's entries (a count, then that
 * many offsets) become pointers likewise (verified from the words; the first two tables have no other user, roles
 * open). With no block the three pointers are cleared. */
#include "path.h"
#include "level_data.h"

/* Only the count is read as a field here; the offsets after it are reached as raw words. */
typedef struct PathOffsetTable {
    unsigned int count;
} PathOffsetTable;

OWN(0x41058c, PathOffsetTable *path_table_0);   /* verified: only paths_load uses it */
OWN(0x410590, PathOffsetTable *path_table_1);   /* verified: only paths_load uses it */
OWN(0x410594, PathNodeTable *path_nodes);   /* path.h names it */

void paths_load(int paths, int count, void *base)
{
    int *block;
    PathOffsetTable *table0;
    PathOffsetTable *table1;
    PathOffsetTable *table2;
    PathOffsetTable *p0;
    PathOffsetTable *t;
    int *slot;
    unsigned int i;
    int e;
    unsigned int n;
    int bse;
    int off;

    block = (int *)paths;
    bse = (int)base;
    if (block == 0) {
        path_table_0 = 0;
        path_table_1 = 0;
        path_nodes = 0;
        return;
    }
    {
        int *vb = (int *)block;
        int b2 = vb[2];
        int b0 = vb[0];
        int b1 = vb[1];
        table2 = b2 ? (PathOffsetTable *)(b2 + bse) : 0;
        table1 = b1 ? (PathOffsetTable *)(b1 + bse) : 0;
        p0 = b0 ? (PathOffsetTable *)(b0 + bse) : 0;
        table0 = p0;
    }
    path_table_0 = p0;
    path_nodes = (PathNodeTable *)table2;
    path_table_1 = table1;

    t = table0;
    if (t != 0) {
        i = 0;
        if (t->count != 0) {
            do {
                off = i << 2;
                slot = (int *)((char *)t + 4);
                slot = (int *)((char *)slot + off);
                t = table0;
                e = *slot;
                i++;
                n = *(volatile unsigned int *)t;
                *slot = e ? e + bse : 0;
            } while (i < n);
        }
    }

    t = table1;
    if (t != 0) {
        i = 0;
        if (t->count != 0) {
            do {
                off = i << 2;
                slot = (int *)((char *)t + 4);
                slot = (int *)((char *)slot + off);
                t = table1;
                e = *slot;
                i++;
                n = *(volatile unsigned int *)t;
                *slot = e ? e + bse : 0;
            } while (i < n);
        }
    }

    t = table2;
    if (t == 0) return;
    i = 0;
    if (t->count == 0) return;
    do {
        off = i << 2;
        slot = (int *)((char *)t + 4);
        slot = (int *)((char *)slot + off);
        t = table2;
        e = *slot;
        i++;
        n = *(volatile unsigned int *)t;
        *slot = e ? e + bse : 0;
    } while (i < n);
}
