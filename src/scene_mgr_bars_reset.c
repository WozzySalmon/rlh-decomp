/* scene_mgr_bars_reset 0x141338: restarts the bars scene: every bar is switched on, takes the scene's value, and gets a random start in 0 .. bar_range - 11. */
#include "scene_mgr.h"
#include "system.h"

void scene_mgr_bars_reset(SceneMgr *mgr)
{
    unsigned int i = 0;

    mgr->bars_cleared = 0;
    if (mgr->bar_count != 0) {
        do {
            mgr->bar_on[i] = 1;
            mgr->bar_values[i] = mgr->bar_value;
            mgr->bar_random[i] = (unsigned int)rand() % (unsigned int)(mgr->bar_range - 10);
            mgr->unknown_210 = 0;
            i++;
        } while (i < mgr->bar_count);
    }
}
