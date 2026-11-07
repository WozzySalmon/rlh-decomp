/* scene_mgr_start 0x1413f8: starts the scene by mode: 1 runs the instant hook and sets a trigger, 2 the struggle (finds its actors, tells them 0x47), 3 resets the bars; then marks it started. */
#include "scene_mgr.h"
#include "trigger.h"

void scene_mgr_start(SceneMgr *mgr)
{
    int data[4];

    switch (mgr->mode) {
    case 1:
        scene_mgr_instant_hook();
        trigger_set(mgr->start_trigger, 1);
        break;
    case 2:
        scene_struggle_flag = 0;
        mgr->struggle_count = 0;
        mgr->struggle_progress = 0;
        scene_mgr_current = mgr;
        mgr->actor_a = actor_by_decl_index(mgr->decl_a);
        mgr->actor_b = actor_by_decl_index(mgr->decl_b);
        mgr->actor_c = actor_by_decl_index(mgr->decl_c);
        if (mgr->actor_b == mgr->actor_a)
            mgr->actor_b = 0;
        if (mgr->actor_c == mgr->actor_a)
            mgr->actor_c = 0;
        data[3] = mgr->message_value;
        if (actor_alive(mgr->actor_a))
            actor_send_message(mgr->actor_a, &mgr->actor, 0x47, (int)data, 0);
        if (actor_alive(mgr->actor_b))
            actor_send_message(mgr->actor_b, &mgr->actor, 0x47, (int)data, 0);
        if (actor_alive(mgr->actor_c))
            actor_send_message(mgr->actor_c, &mgr->actor, 0x47, (int)data, 0);
        break;
    case 3:
        scene_mgr_bars_reset(mgr);
        break;
    }
    mgr->started = 1;
}
