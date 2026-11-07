/* sound_actor_active 0x12af58: whether a sound actor should be playing now:
 * its triggers are set and the controlled actor and/or the camera are in
 * its range and region, with the last tests kept for hysteresis. */
#include "gameplay.h"
#include "sound.h"
#include "camera.h"
#include "attach.h"
#include "effect.h"

static RwV3d *actor_point(Actor *a)
{
    return a->attach ? actor_target_position(a->attach) : &a->pos;
}

int sound_actor_active(Actor *actor)
{
    SoundActorData *s = (SoundActorData *)((char *)actor + 0x168);
    int have_triggers, has_region, has_range, triggers_ok = 0;
    int near_actor, near_camera, result;
    int mode, mode2;

    have_triggers = (s->near_trigger_a != 255) ? (s->near_trigger_b != 255) : 0;
    has_range = s->play_arg_b > 0.0f;
    has_region = s->region != 0;
    if (have_triggers) {
        if (trigger_get(s->near_trigger_a))
            triggers_ok = trigger_get(s->near_trigger_b) != 0;
        if (!has_region && !has_range)
            return triggers_ok;
    }
    near_actor = s->was_near_actor;
    near_camera = s->was_near_camera;
    mode = s->range_mode;
    mode2 = s->range_mode2;
    if (have_triggers || has_region || has_range) {
        if (!(mode == 1 && mode2 == 1)) {
            float dist, h, h2;
            int in_region = 0, in_range = 0;
            RwV3d a = *actor_point(actor);
            RwV3d b = *actor_point(controlled_actor);

            dist = vu0_distance(&a, &b);
            h = controlled_actor->height;
            h2 = h + h;
            if (1.7f < h2)
                h2 = h;
            if (has_region)
                in_region = region_contains_point(h2, actor_point(controlled_actor), s->region) != 0;
            if (has_range && dist <= s->play_arg_b)
                in_range = 1;
            if (!have_triggers || triggers_ok)
                near_actor = (!has_region || in_region) && (!has_range || in_range);
            else
                near_actor = 0;
        }
        if (mode != 0 || mode2 != 0) {
            float dist;
            int in_region = 0, in_range = 0;
            RwV3d eye, a;

            camera_eye_position(&eye, &game_camera);
            a = *actor_point(actor);
            dist = vu0_distance(&eye, &a);
            if (has_region)
                in_region = region_contains_point(actor_point(controlled_actor)->y + 1.7f, &eye, s->region) != 0;
            if (has_range && dist <= s->play_arg_b)
                in_range = 1;
            if (!have_triggers || triggers_ok)
                near_camera = (!has_region || in_region) && (!has_range || in_range);
            else
                near_camera = 0;
        }
    }
    result = s->active_result;
    mode = s->range_mode;
    mode2 = s->range_mode2;
    if (mode == 0 && s->was_near_actor == 0 && near_actor) {
        result = 1;
    } else if (mode == 1 && s->was_near_camera == 0 && near_camera) {
        result = 1;
    } else if (near_actor && near_camera) {
        result = 1;
    }
    if (mode2 == 0 && s->was_near_actor != 0 && !near_actor) {
        result = 0;
    } else if (mode2 == 1 && s->was_near_camera != 0 && !near_camera) {
        result = 0;
    } else if (!near_actor && !near_camera) {
        result = 0;
    }
    s->was_near_actor = near_actor;
    s->was_near_camera = near_camera;
    s->active_result = result;
    return result;
}
