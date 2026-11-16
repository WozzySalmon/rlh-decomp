/* scene_mgr_bars_reset 0x141338: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the data
 * block base is one pointer (+0x168) for the scalar fields and the three bar arrays step as pointers started from
 * pinned temporaries set before the count test (a compiler nudge)).
 * Restarts the bars scene: every bar is switched on, takes the scene's value, and gets a random start in 0 ..
 * bar_range - 11. */
#include "scene_mgr.h"
#include "system.h"

#define D_INT(d, off) (*(int *)((char *)(d) + (off)))

void scene_mgr_bars_reset(SceneMgr *mgr)
{
    char *d = (char *)ACTOR_DATA(mgr);    /* the original builds the data block's base (+0x168) and reads the fields off it */
    register int *t_on asm("$3") = mgr->bar_on;        /* nudge: the original forms the three array starts before the test, then copies them into the loop's own pointers; no call between the set and the copies, so the caller-saved pins are safe */
    register int *t_values asm("$4") = mgr->bar_values;
    register int *t_random asm("$5") = mgr->bar_random;
    int *on, *values, *random;
    unsigned int i = 0;

    D_INT(d, 0xdc) = 0;                    /* bars_time */
    if (D_INT(d, 0x8c) != 0) {             /* bar_count */
        random = t_random;
        values = t_values;
        on = t_on;
        do {
            *on++ = 1;
            i++;
            *values++ = D_INT(d, 0x6c);    /* bar_value */
            *random++ = (unsigned int)rand() % (unsigned int)(D_INT(d, 0x48) - 10);   /* bar_range */
            D_INT(d, 0xa8) = 0;            /* bar_index */
        } while (i < (unsigned int)D_INT(d, 0x8c));
    }
}
