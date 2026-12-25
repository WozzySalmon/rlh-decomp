/* ammo_lob_at_target 0x14e830: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since the length is
 * one of maths.h's inline VU0 helpers, with their volatile scratch buffer).
 * Sets the velocity of a lobbed shot (flag 1) so it lands on `target`.
 * The target answers message 0x7e with its aim point. With a target level with the shot (within 1)
 * a flag 8 shot flies at 45 degrees, its speed cut to sqrt(distance x 9.8) when that is lower;
 * otherwise the angle is the record's (lob_angle, degrees) and, when the distance asks for less than
 * the speed allows, the low arc asin(distance x 9.8 / speed^2) / 2. A target at another height
 * gets its speed from ammo_ballistic_speed (stored in the record). The velocity is the speed
 * split by that angle over the horizontal direction to the target (verified). */
#include "ammo.h"
#include "attach.h"
#include "maths.h"
#include "system.h"

static __inline__ void v3_copy(RwV3d *d, RwV3d *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void v3_sub_to(RwV3d *dst, RwV3d *a, RwV3d *b)
{
    RwV3d tmp;
    float x = a->x - b->x, y = a->y - b->y, z = a->z - b->z;

    tmp.x = x;
    tmp.y = y;
    tmp.z = z;
    dst->x = tmp.x;
    dst->y = tmp.y;
    dst->z = tmp.z;
}

static __inline__ void v3_scale_to(RwV3d *dst, RwV3d *v, float k)
{
    RwV3d tmp;
    float x = k * v->x, y = k * v->y, z = k * v->z;

    tmp.x = x;
    tmp.y = y;
    tmp.z = z;
    dst->x = tmp.x;
    dst->y = tmp.y;
    dst->z = tmp.z;
}

void ammo_lob_at_target(Actor *actor, Actor *target)
{
    AmmoRecord *r = &((Ammo *)actor)->r;
    RwV3d dir, aim, pos, delta;
    RwV3d *p;
    float height, dist, inv, angle, speed, ratio, reach, grav;
    int idx, idx2;

    if (actor->attach)
        v3_copy(&dir, &path_point_position(actor->attach)->at);
    else
        v3_copy(&dir, &actor->forward);
    actor_send_message(target, actor, 0x7e, (int)&aim, 0);
    p = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    v3_copy(&pos, p);
    height = pos.y - aim.y;
    aim.y = pos.y; /* the original stores this dead value */
    v3_sub_to(&delta, &aim, &pos);
    dist = vec3_length_inline(&delta);
    inv = 1.0f / dist;
    v3_scale_to(&dir, &delta, inv);

    {
        float ah = __builtin_fabsf(height);

        if (ah < 1.0f) {
            if (r->flags & 8) {
                angle = 0.7853982f;
                reach = vu0_sqrt(dist * 9.8f);
                speed = r->speed;
                if (reach < speed) {
                    r->speed = reach;
                    speed = reach;
                }
            } else {
                angle = r->lob_angle * 0.017453292f;
                grav = 9.8f;
                speed = r->speed;
                ratio = dist * grav / (speed * speed);
                /* nudge: masking inside the subscript keeps mfc1 in v0 and sin_table in v1 */
                idx = (int)((angle + angle) * 2048.0f / 6.2831855f);
                if (ratio < sin_table[idx & 0x7ff]) {
                    angle = asinf(ratio) * 0.5f;
                    speed = r->speed;
                }
            }
        } else {
            float k2;
            float deg;
            float raw;

            raw = ammo_ballistic_speed(r->speed, dist, r->lob_angle, height);
            r->speed = raw;
            deg = r->lob_angle;
            k2 = 0.017453292f;
            angle = deg * k2;
            speed = raw;
        }
    }
    idx2 = (int)(angle * 2048.0f / 6.2831855f);
    {
        float s = sin_table[idx2 & 0x7ff] * speed;
        float c = cos_table[idx2 & 0x7ff] * speed;

        r->velocity.y = s;
        r->velocity.x = c * dir.x;
        r->velocity.z = c * dir.z;
    }
}
