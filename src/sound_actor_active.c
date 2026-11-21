/* sound_actor_active 0x12af58: UNCHECKED (match_check.py: NO MATCH, 218 words differ, ours 294 words, original
 * 301; the first VU0 block's pointer is in v1 where the original uses v0, so its vector copies and the float
 * registers after it still move).
 * The forced match's notes: the region point is a block-local passed through a0, the call's
 * pointer pins stay, one input-only asm keeps a region test plain, and the camera height add is hoisted above its
 * test. Plain C now keeps the controlled actor in a2 across the actor_target_position call: one local is re-read
 * from controlled_actor after the call, as the original's fresh load does.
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

/* The VU0 distance as scriptent_update_common inlines it: two 16-byte blocks (u_long128) reached through one
 * pointer to the first, the second point at p[4]. The asm writes $2 (cfc2) without naming it as clobbered, as the
 * original's evidently did; both copies go through the block pointer, so the loads read the stored vectors. */
static __inline__ void reserve_block(void *b)
{
    (void)b;
}

static __inline__ float active_distance(RwV3d *a, RwV3d *b, u_long128 *blocks)
{
    float *pa;
    float *pb;
    float r;

    pa = (float *)blocks;
    pb = (float *)(blocks + 1);
    pa[0] = a->x; pa[1] = a->y; pa[2] = a->z;
    pa[4] = b->x; pa[5] = b->y; pa[6] = b->z;
    __asm__ __volatile__(
        "lqc2 $vf4, 0(%1)\n\t"
        "lqc2 $vf5, 0(%2)\n\t"
        "vsub.xyz $vf5, $vf5, $vf4\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vsqrt Q, $vf4x\n\t"
        "vwaitq\n\t"
        "cfc2 $2, $vi22\n\t"
        "mtc1 $2, %0"
        : "=f"(r) : "r"(pa), "r"(pb) : "memory");
    return r;
}

int sound_actor_active(Actor *actor)
{
    SoundActorData *s = (SoundActorData *)(ACTOR_DATA(actor));
    int have_triggers, has_region, triggers_ok;
    int has_range;
    int near_actor, near_camera, result;
    RwV3d a, b, c, pad;
    u_long128 blocks[2];
    RwV3d *p, *r, *pt;
    RwV3d *q;
    float dist, h, h2;
    Actor *cb;
    int mode, mode2;

    reserve_block(&pad);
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
            RwV3d *pa0;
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
            dist = active_distance(&a, &b, blocks);
            h = ca->height;
            h2 = h + h;
            if (1.7f < h2)
                h2 = h;
            if (has_region) {
                if (ca->attach != 0) {
                    pt = actor_target_position(ca->attach);
                } else {
                    pt = &ca->pos;
                }
                pa0 = pt;
                in_region = region_contains_point(h2, pa0, s->region) != 0;
            } else {
                in_region = 0;
            }
            in_range = (has_range && dist <= s->play_arg_b) ? 1 : 0;
            near_actor = (!have_triggers || triggers_ok) && ((!has_region || in_region) && (!has_range || in_range)) ? 1 : 0;
        }
        if (s->range_mode != 0 || s->range_mode2 != 0) {
            unsigned char in_region;
            int in_range;
            camera_eye_position(&a, &game_camera);
            r = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
            b.x = r->x; b.y = r->y; b.z = r->z;
            c.x = a.x; c.y = a.y; c.z = a.z;
            dist = active_distance(&b, &c, blocks);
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
            in_range = (has_range && dist <= s->play_arg_b) ? 1 : 0;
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
