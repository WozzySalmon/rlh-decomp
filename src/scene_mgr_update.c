/* scene_mgr_update 0x141560: one update of the scene manager: waits for its trigger to start, then runs the
 * struggle scene (mode 2) or the bars scene (mode 3: moving bars the player stops with the button). */
#include "scene_mgr.h"
#include "system.h"
#include "screen.h"
#include "trigger.h"

void scene_mgr_update(SceneMgr *mgr)
{
    unsigned int i;
    unsigned int range;
    int *value_from = &mgr->bar_value;      /* +0x1d4 */
    int *value_to = mgr->bar_value_to;      /* +0x1e4 */

    if (mgr->started == 0) {
        if (trigger_get(mgr->run_trigger))
            scene_mgr_start(mgr);
        return;
    }
    if (mgr->mode == 2) {
        if (mgr->struggle_progress < mgr->struggle_goal
            && actor_alive(mgr->actor_a)
            && (mgr->actor_b == 0 || actor_alive(mgr->actor_b))
            && (mgr->actor_c == 0 || actor_alive(mgr->actor_c))
            && trigger_get(mgr->run_trigger)) {
            if (pad_pressed & 0x40)
                mgr->struggle_count += mgr->struggle_add;
            scene_mgr_struggle_step(mgr, pad_pressed & 0x40);
            return;
        }
        trigger_set(mgr->run_trigger, 0);
        mgr->started = 0;
        scene_mgr_current = 0;
        if (mgr->struggle_goal <= mgr->struggle_progress)
            trigger_set(mgr->start_trigger, 1);
        return;
    }
    if (mgr->mode != 3)
        return;

    scene_bars_current = mgr;
    mgr->bars_time = mgr->bars_time + 0.033333335f;
    if (!trigger_get(mgr->run_trigger))
        goto end;
    if (pad_pressed & 0x800) {
        trigger_set(mgr->run_trigger, 0);
        trigger_set(mgr->cancel_trigger, 1);
        goto end;
    }
    if (mgr->time_limit < mgr->bars_time) {     /* out of time */
        if (mgr->retry_on_timeout == 0) {
            trigger_set(mgr->run_trigger, 0);
            trigger_set(mgr->cancel_trigger, 1);
        } else {
            if (trigger_get(mgr->run_trigger)) {
                scene_mgr_bars_reset(mgr);
                return;
            }
            trigger_set(mgr->run_trigger, 0);
        }
        goto end;
    }
    if (pad_pressed & 0x40) {                   /* button: test the bar being played */
        unsigned int b = mgr->bar_index;
        int zone_start, zone_len;

        range = mgr->bar_range;
        zone_start = (int)(mgr->bar_zone_start[b] * (float)range);
        zone_len = (int)(mgr->bar_zone_length[b] * (float)range);
        if (mgr->bar_random[b] < zone_start || zone_start + zone_len < mgr->bar_random[b] + 10) {
            /* missed: the bar jumps to one end */
            mgr->bar_random[b] = ((float)rand() * 4.6566128730773926e-10f < 0.5f) ? 0 : mgr->bar_range - 10;
        } else if (b < mgr->bar_count - 1) {
            mgr->bar_index = b + 1;
        } else {
            trigger_set(mgr->run_trigger, 0);
            trigger_set(mgr->start_trigger, 1);
            goto end;
        }
    }
    for (i = mgr->bar_index; i < mgr->bar_count; i++) {
        if (mgr->bar_on[i] != -1 && mgr->bar_on[i] != 1)
            mgr->bar_on[i] = 1;
        if (value_from[i] != value_to[i]) {
            if ((update_counter + i * 2) % 30 == 0)
                mgr->bar_values[i] = value_from[i]
                    + (int)((float)rand() * 4.6566128730773926e-10f * (float)(unsigned int)(value_to[i] - value_from[i]));
        }
        mgr->bar_random[i] += mgr->bar_on[i] * mgr->bar_values[i];
        if (mgr->bar_random[i] < 0) {
            mgr->bar_random[i] = 0;
            mgr->bar_on[i] = 1;
        }
        if (mgr->bar_range - 10 < mgr->bar_random[i]) {
            mgr->bar_random[i] = mgr->bar_range - 10;
            mgr->bar_on[i] = -1;
        }
    }
    return;
end:
    mgr->started = 0;
    scene_bars_current = 0;
}
