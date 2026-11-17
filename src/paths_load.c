/* paths_load 0x1cb780: byte for byte the original's (match_check.py: MATCH, 2026-11-17, a memory fence in the head
 * puts the table-2 and table-0 conditionals in the original order; tying the table-0 pointer copy both before that
 * fence and just before the first loop, and tying each guard's table pointer with the loop table as an input,
 * gives the original's a3-based guards and daddu t1 copy).
 * The level's paths block (three offsets: tables 0, 1 and 2) is relocated: each offset becomes a pointer (base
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

void paths_load(int paths, int count, void *base)
{
    int *block;
    PathOffsetTable *table0;
    PathOffsetTable *table1;
    PathOffsetTable *table2;
    PathOffsetTable *p0;
    register PathOffsetTable *t asm("$7");
    register int *slot asm("$4");
    register unsigned int i asm("$6");
    register int e asm("$5");
    register unsigned int n asm("$3");
    register int bse asm("$8");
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
        volatile int *vb = (volatile int *)block;
        register int b2 asm("$5") = vb[2];
        register int b0 asm("$4") = vb[0];
        register int b1 asm("$6") = vb[1];
        table2 = b2 ? (PathOffsetTable *)(b2 + bse) : 0;
        asm("" : "=r"(table2) : "0"(table2));
        table1 = b1 ? (PathOffsetTable *)(b1 + bse) : 0;
        p0 = b0 ? (PathOffsetTable *)(b0 + bse) : 0;
        asm("" : "=r"(table0) : "0"(p0)); /* nudge */
        asm volatile("" ::: "memory"); /* nudge */
    }
    path_table_0 = p0;
    path_nodes = (PathNodeTable *)table2;
    path_table_1 = table1;

    asm("" : "=r"(table0) : "0"(table0)); /* nudge */
    t = table0;
    if (t == 0) goto second;
    i = 0;
    asm("" : "=r"(t) : "0"(t), "r"(table0)); /* nudge: guard reads the loop table register */
    if (t->count == 0) goto second;
    do { } while (0);
next0:
    off = i << 2;
    asm("" : "=r"(off) : "0"(off));
    slot = (int *)((char *)t + 4);
    asm volatile("" : : "r"(slot));
    slot = (int *)((char *)slot + off);
    asm volatile("" ::: "memory");
    t = table0;
    asm("" : "=r"(t) : "0"(t));
    asm volatile("" : : "r"(t));
    e = *slot;
    i++;
    asm volatile("" ::: "memory");
    n = *(volatile unsigned int *)t;
    *slot = e ? e + bse : 0;
    if (i < n) goto next0;

second:
    t = table1;
    if (t == 0) goto third;
    i = 0;
    asm("" : "=r"(t) : "0"(t), "r"(table1)); /* nudge: guard reads the loop table register */
    if (t->count == 0) goto third;
    do { } while (0);
next1:
    off = i << 2;
    asm("" : "=r"(off) : "0"(off));
    slot = (int *)((char *)t + 4);
    asm volatile("" : : "r"(slot));
    slot = (int *)((char *)slot + off);
    asm volatile("" ::: "memory");
    t = table1;
    asm("" : "=r"(t) : "0"(t));
    asm volatile("" : : "r"(t));
    e = *slot;
    i++;
    asm volatile("" ::: "memory");
    n = *(volatile unsigned int *)t;
    *slot = e ? e + bse : 0;
    if (i < n) goto next1;

third:
    t = table2;
    if (t == 0) return;
    i = 0;
    asm("" : "=r"(t) : "0"(t), "r"(table2)); /* nudge: guard reads the loop table register */
    if (t->count == 0) return;
    do { } while (0);
next2:
    off = i << 2;
    asm("" : "=r"(off) : "0"(off));
    slot = (int *)((char *)t + 4);
    asm volatile("" : : "r"(slot));
    slot = (int *)((char *)slot + off);
    asm volatile("" ::: "memory");
    t = table2;
    asm("" : "=r"(t) : "0"(t));
    asm volatile("" : : "r"(t));
    e = *slot;
    i++;
    asm volatile("" ::: "memory");
    n = *(volatile unsigned int *)t;
    *slot = e ? e + bse : 0;
    if (i < n) goto next2;
}
