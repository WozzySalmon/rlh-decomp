/* sound_actor_active 0x12af58: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since the region
 * point is a block-local passed through a0, the region flag is no longer pinned to v0, input-only asms keep both
 * region tests plain, and the camera height add is hoisted above its test).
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

/* The VU0 distance as scriptent_update_common inlines it: one aligned float[8] through a pinned pointer. */
static __inline__ void reserve_block(void *b)
{
    (void)b;
}

static __inline__ float active_distance(RwV3d *a, RwV3d *b, float *buf)
{
    register float *pa asm("$2");   /* nudge: the original reaches the first vector through v0 */
    register float *pb asm("$3");   /* nudge: the original reaches the second vector through v1 */
    float r;

    pa = buf;
    pb = buf + 4;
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
        : "=f"(r) : "r"(pa), "r"(pb) : "$2", "memory");
    return r;
}

int sound_actor_active(Actor *actor)
{
    SoundActorData *s = (SoundActorData *)(ACTOR_DATA(actor));
    int have_triggers, has_region, triggers_ok;
    register int has_range asm("$21");   /* nudge: the original keeps the range flag in s5 */
    int near_actor, near_camera, result;
    RwV3d a, b, c, pad;
    float vec2[8] __attribute__((aligned(16)));
    RwV3d *p, *r, *pt;
    Actor *ca2;
    register RwV3d *q asm("$5");   /* nudge: the second actor point stays in a1 */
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
            register int in_range asm("$3");    /* nudge: the range flag stays in v1 */
            register Actor *ca asm("$6");   /* nudge: the controlled actor pointer is in a2 until the call */
            register RwV3d *pa0 asm("$4");   /* nudge: the region point is built in a0 before the call */
            p = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
            a.x = p->x; a.y = p->y; a.z = p->z;
            ca = controlled_actor;
            if (ca->attach) {
                q = actor_target_position(ca->attach);
                ca2 = controlled_actor;   /* fresh read after the call */
            } else {
                ca2 = controlled_actor;
                q = &ca2->pos;
            }
            b.x = q->x; b.y = q->y; b.z = q->z;
            dist = active_distance(&a, &b, (float *)&c);
            h = ca2->height;
            h2 = h + h;
            if (1.7f < h2)
                h2 = h;
            if (has_region) {
                if (ca2->attach != 0) {
                    /* nudge: keep the fall-through point address live on this path, so the test stays a plain beq */
                    asm volatile("" : : "r"(&ca2->pos));
                    pt = actor_target_position(ca2->attach);
                } else {
                    pt = &ca2->pos;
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
            register int in_range asm("$3");    /* nudge: the range flag stays in v1 */
            register Actor *ca asm("$6");   /* nudge: the controlled actor pointer is in a2 until the call */
            camera_eye_position(&a, &game_camera);
            r = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
            b.x = r->x; b.y = r->y; b.z = r->z;
            c.x = a.x; c.y = a.y; c.z = a.z;
            dist = active_distance(&b, &c, vec2);
            cb = controlled_actor;   /* fresh read, as in the original's camera block */
            {
                register float cy asm("$f1");   /* nudge: the point's y stays in f1 until the add */
                register float k asm("$f0");    /* nudge: the 1.7 constant stays in f0 */
                float h3;
                cy = actor_point(cb)->y;
                k = 1.7f;
                h3 = cy + k;
                in_region = 0;
                if (has_region) {
                    /* nudge: keep the false value live on this path, so the test stays a plain beq */
                    asm volatile("" : : "r"(in_region));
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
