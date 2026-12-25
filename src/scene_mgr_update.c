/* scene_mgr_update 0x141560: byte for byte the original's (match_check.py: MATCH, 2026-12-24, since each way out of
 * the bars scene ends it itself and returns, the array pointers are set after the time and the current scene, and
 * the random range is worked out before rand() is called).
 * One update of the scene manager: waits for its trigger to start, then runs the
 * struggle scene (mode 2) or the bars scene (mode 3: moving bars the player stops with the button). */
#include "scene_mgr.h"
#include "system.h"
#include "screen.h"
#include "trigger.h"
#include "rand.h"

/* the manager's data block, which the original keeps in a register of its own */
#define DATA DATA_OWNER(SceneMgr, block)

/* 0..1 */
#define RAND_FRACTION() ((float)rand() * 4.6566128730773926e-10f)

/* The bars scene is over. */
static __inline__ void scene_bars_end(char *block)
{
    DATA->started = 0;
    scene_bars_current = 0;
}

/* 0 to range */
static __inline__ float rand_to(float range)
{
    return RAND_FRACTION() * range;
}

void scene_mgr_update(SceneMgr *mgr)
{
    char *block = (char *)mgr + 0x168;

    if (!DATA->started) {
        if (trigger_get(DATA->run_trigger))
            scene_mgr_start(mgr);
    } else if (DATA->mode == 2) {
        if (DATA->struggle_progress >= DATA->struggle_goal || !actor_alive(DATA->actor_a)
            || (DATA->actor_b && !actor_alive(DATA->actor_b)) || (DATA->actor_c && !actor_alive(DATA->actor_c))
            || !trigger_get(DATA->run_trigger)) {
            trigger_set(DATA->run_trigger, 0);
            DATA->started = 0;
            scene_mgr_current = 0;
            if (DATA->struggle_progress >= DATA->struggle_goal)
                trigger_set(DATA->start_trigger, 1);
        } else {
            int pressed = pad_pressed & 0x40;

            if (pressed)
                DATA->struggle_count += DATA->struggle_add;
            scene_mgr_struggle_step(mgr, pressed);
        }
    } else if (DATA->mode == 3) {
        float *zone_start;
        float *zone_length;
        int *random;
        int *on;
        int *values;
        int *from;
        int *to;
        unsigned int i;

        DATA->bars_time += 0.033333335f;
        scene_bars_current = mgr;
        zone_start = mgr->bar_zone_start;
        zone_length = mgr->bar_zone_length;
        random = mgr->bar_position;
        on = mgr->bar_direction;
        values = mgr->bar_speed;
        from = &mgr->bar_value;
        to = mgr->bar_value_to;
        if (!trigger_get(DATA->run_trigger)) {
            scene_bars_end(block);
            return;
        }
        if (pad_pressed & 0x800) {
            trigger_set(DATA->run_trigger, 0);
            trigger_set(DATA->cancel_trigger, 1);
            scene_bars_end(block);
            return;
        }
        if (DATA->bars_time > DATA->time_limit) {
            if (DATA->retry_on_timeout) {
                if (trigger_get(DATA->run_trigger)) {
                    scene_mgr_bars_reset(mgr);
                    return;
                }
                trigger_set(DATA->run_trigger, 0);
                scene_bars_end(block);
                return;
            }
            trigger_set(DATA->run_trigger, 0);
            trigger_set(DATA->cancel_trigger, 1);
            scene_bars_end(block);
            return;
        }
        if (pad_pressed & 0x40) {
            unsigned int bar = DATA->bar_index;
            int start = (int)(zone_start[bar] * (float)(unsigned int)DATA->bar_range);
            int end = start + (int)(zone_length[bar] * (float)(unsigned int)DATA->bar_range);

            if (random[bar] >= start && random[bar] + 10 <= end) {
                if ((unsigned int)DATA->bar_index >= DATA->bar_count - 1) {
                    trigger_set(DATA->run_trigger, 0);
                    trigger_set(DATA->start_trigger, 1);
                    scene_bars_end(block);
                    return;
                }
                DATA->bar_index++;
            } else {
                random[bar] = RAND_FRACTION() < 0.5f ? 0 : DATA->bar_range - 10;
            }
        }
        for (i = DATA->bar_index; i < DATA->bar_count; i++) {
            if (on[i] != -1 && on[i] != 1)
                on[i] = 1;
            if (from[i] != to[i]) {
                if ((update_counter + i * 2) % 30 == 0)
                    values[i] = from[i] + (int)(rand_to((unsigned int)(to[i] - from[i])));
            }
            random[i] += on[i] * values[i];
            if (random[i] < 0) {
                random[i] = 0;
                on[i] = 1;
            }
            if (random[i] > DATA->bar_range - 10) {
                random[i] = DATA->bar_range - 10;
                on[i] = -1;
            }
        }
    }
}
