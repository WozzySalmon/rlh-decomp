/* sound_actor_active 0x12af58: UNCHECKED (match_check.py: NO MATCH, 3 words differ, ours 301 words, original 301;
 * the region call sets its height argument before the point where the original sets the point first and the height
 * in the call's delay slot, and one branch is a branch-likely; 2026-11-21: both VU0 distances written out where
 * they are used, 218 -> 3).
 * Plain C keeps the controlled actor in a2 across the actor_target_position call: one local is re-read from
 * controlled_actor after the call, as the original's fresh load does.
 * Whether a sound actor should be playing now:
 * its triggers are set and the controlled actor and/or the camera are in
 * its range and region, with the last tests kept for hysteresis. */
#include "gameplay.h"
#include "sound.h"
#include "camera.h"
#include "attach.h"
#include "effect.h"

static __inline__ RwV3d *actor_point(Actor *a)
{
    return a->attach ? actor_target_position(a->attach) : &a->pos;
}

/* The two VU0 distances are maths.h's VU0_DISTANCE_T8, written out where they are used: the actor one on `t`; the
 * camera one copies the eye into the first half of `t` (T_POINT) and takes the distance on `u` (verified: the
 * original's slots at sp+32 and sp+64). */
#define T_POINT(n) ((RwV3d *)(t + 4 * (n)))

int sound_actor_active(Actor *actor)
{
    SoundActorData *s = (SoundActorData *)(ACTOR_DATA(actor));
    int have_triggers, has_region, triggers_ok;
    int has_range;
    int near_actor, near_camera, result;
    RwV3d a, b;
    float t[8] __attribute__((aligned(16)));
    float u[8] __attribute__((aligned(16)));
    RwV3d *p, *r;
    RwV3d *q;
    float dist, h, h2;
    Actor *cb;
    int mode, mode2;

    have_triggers = 0;
    if (s->near_trigger_a != 255)
        have_triggers = s->near_trigger_b != 255;
    has_range = 1;
    has_region = s->region != 0;
    if (!(s->play_arg_b > 0.0f))
        has_range = 0;
    triggers_ok = 0;
    if (have_triggers) {
        if (trigger_get(s->near_trigger_a))
            triggers_ok = trigger_get(s->near_trigger_b) != 0;
        if (!has_region && !has_range)
            return triggers_ok;
    }
    near_actor = s->was_near_actor;
    near_camera = s->was_near_camera;
    if (have_triggers || has_region || has_range) {
        if (!(s->range_mode == 1 && s->range_mode2 == 1)) {
            unsigned char in_region;
            int in_range;
            Actor *ca;
            p = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
            a.x = p->x; a.y = p->y; a.z = p->z;
            ca = controlled_actor;
            if (ca->attach) {
                q = actor_target_position(ca->attach);
                ca = controlled_actor;   /* fresh read after the call */
            } else {
                q = &ca->pos;
            }
            b.x = q->x; b.y = q->y; b.z = q->z;
            VU0_DISTANCE_T8(dist, t, a, b);
            h = ca->height;
            h2 = h + h;
            if (1.7f < h2)
                h2 = h;
            if (has_region) {
                in_region = region_contains_point(h2, actor_point(ca), s->region) != 0;
            } else {
                in_region = 0;
            }
            in_range = (has_range && dist <= s->play_arg_b) ? 1 : 0;
            near_actor = (!have_triggers || triggers_ok) && ((!has_region || in_region) && (!has_range || in_range)) ? 1 : 0;
        }
        if (s->range_mode != 0 || s->range_mode2 != 0) {
            unsigned char in_region;
            int in_range;
            float dist2;
            camera_eye_position(&a, &game_camera);
            r = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
            b.x = r->x; b.y = r->y; b.z = r->z;
            T_POINT(0)->x = a.x; T_POINT(0)->y = a.y; T_POINT(0)->z = a.z;
            VU0_DISTANCE_T8(dist2, u, b, *T_POINT(0));
            cb = controlled_actor;   /* fresh read, as in the original's camera block */
            {
                float cy;
                float k;
                float h3;
                cy = actor_point(cb)->y;
                k = 1.7f;
                h3 = cy + k;
                in_region = 0;
                if (has_region) {
                    in_region = region_contains_point(h3, &a, s->region) != 0;
                }
            }
            in_range = (has_range && dist2 <= s->play_arg_b) ? 1 : 0;
            near_camera = (!have_triggers || triggers_ok) && ((!has_region || in_region) && (!has_range || in_range)) ? 1 : 0;
        }
    }
    result = s->active_result;
    mode = s->range_mode;
    mode2 = s->range_mode2;
    if (mode == 0 && s->was_near_actor == 0 && near_actor)
        goto result_on;
    if (mode == 1 && s->was_near_camera == 0 && near_camera)
        goto result_on;
    if (near_actor && near_camera)
        goto result_on;
    goto result_tests;
result_on:
    result = 1;
result_tests:
    if (mode2 == 0 && s->was_near_actor != 0 && !near_actor)
        goto result_off;
    if (mode2 == 1 && s->was_near_camera != 0 && !near_camera)
        goto result_off;
    if (!near_actor && !near_camera)
        goto result_off;
    goto result_store;
result_off:
    result = 0;
result_store:
    s->was_near_actor = near_actor;
    s->was_near_camera = near_camera;
    s->active_result = result;
    return result;
}
