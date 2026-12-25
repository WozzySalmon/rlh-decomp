/* scene_mgr_bars_reset 0x141338: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the data
 * block base is one pointer (+0x168) for the scalar fields and the three bar arrays step as pointers started from
 * temporaries set before the count test).
 * Restarts the bars scene: every bar is switched on, takes the scene's value, and gets a random start in 0 ..
 * bar_range - 11. */
#include "scene_mgr.h"
#include "system.h"

/* The manager seen from its data block's base: the fields are read off that base, as the original does. */
#define MGR(d) DATA_OWNER(SceneMgr, d)

void scene_mgr_bars_reset(SceneMgr *mgr)
{
    char *d = (char *)ACTOR_DATA(mgr);    /* the original builds the data block's base (+0x168) and reads the fields off it */
    int *t_on = mgr->bar_direction;
    int *t_values = mgr->bar_speed;
    int *t_random = mgr->bar_position;
    int *on, *values, *random;
    unsigned int i = 0;

    MGR(d)->bars_time = 0;
    if (MGR(d)->bar_count != 0) {
        random = t_random;
        values = t_values;
        on = t_on;
        do {
            *on++ = 1;
            i++;
            *values++ = MGR(d)->bar_value;
            *random++ = (unsigned int)rand() % (unsigned int)(MGR(d)->bar_range - 10);
            MGR(d)->bar_index = 0;
        } while (i < MGR(d)->bar_count);
    }
}
