/* weapon_lock_on 0x146ad8: a shot hit `hit`. Works out where (the given point, the water's surface for water, else asks the actor by message 0x7e), leaves the shot trail, and if the hit is within the weapon's lock range plus the actor's body radius and the weapon does damage: records the hit actor, then for water ripples and sparks, otherwise sparks, a hit sound and message 10 (the damage) to the actor. */
#include "weapon.h"
#include "water.h"
#include "attach.h"
#include "body.h"
#include "fx.h"
#include "system.h"

void impact_sparks(RwV3d *position, int a1, int count, unsigned char *colour, RwV3d *normal, RwV3d *direction, int a6, float f12, float f13);   /* 0x1c43f0 */
void weapon_shot_trail(Weapon *weapon, RwV3d *normal, RwV3d *from, RwV3d *point);   /* 0x146230 */
void weapon_lock_on(Weapon *weapon, Actor *hit, int a2, RwV3d *point, int a4);   /* 0x146ad8 */

/* Where an actor is: its attachment's target position, else its own (verified). */
static RwV3d *position_of(Actor *actor)
{
    return actor->attach ? actor_target_position(actor->attach) : &actor->pos;
}

/* Its forward axis: the attachment's row at +0x20, else its own (verified). */
static RwV3d *forward_of(Actor *actor)
{
    return actor->attach ? (RwV3d *)((char *)path_point_position(actor->attach) + 0x20) : &actor->forward;
}

void weapon_lock_on(Weapon *weapon, Actor *hit, int alt, RwV3d *point, int a4)
{
    Actor *actor = &weapon->actor;
    RwV3d p, q, r, s, s50, s60;
    int water = 0;
    float body_radius, lock_range;

    if (point == 0 || a4 == 0) {
        if (hit->kind == 0x18) {                       /* water */
            if (point) {
                p = *point;
            } else {
                RwV3d *from = &actor->pos;
                RwV3d *fwd;

                if (actor->attach)
                    from = actor_target_position(actor->attach);
                lock_range = weapon->lock_range;
                fwd = forward_of(actor);
                s60 = *fwd;
                s50.x = lock_range * s60.x;
                s50.y = lock_range * s60.y;
                s50.z = lock_range * s60.z;
                p.x = from->x + s50.x;
                p.y = from->y + s50.y;
                p.z = from->z + s50.z;
            }
            water = 1;
            if (water_segment_test(hit, position_of(actor), &p, &r)) {
                q = *forward_of(actor);
                p = r;
            }
        } else if (point == 0 || (hit->class_flags & 0x87) != 0) {
            actor_send_message(hit, actor, 0x7e, (int)&p, point);
        } else {
            p = *point;
        }
    } else {
        p = *point;
    }

    r = p;
    weapon_shot_trail(weapon, &r, 0, 0);

    s = *position_of(actor);
    s50 = s;
    s60 = p;
    body_radius = hit->body ? ((Body *)hit->body)->radius : 0.0f;
    if (vu0_distance(&s50, &s60) > weapon->lock_range + body_radius)
        return;
    if (weapon->damage <= 0)
        return;

    weapon->last_hit = hit;
    if (water) {
        r.x = -q.x;
        r.y = -q.y;
        r.z = -q.z;
        water_shot_ripple(hit, &p, 1.0f);
        if (weapon->hit_kind != 9)
            impact_sparks(&p, 3, 8, 0, &q, &r, 0, 2.0f, 4.905000209808350f);
        return;
    }
    if (hit->kind != 7 && hit->kind != 5 && hit->kind != 6 && hit->kind != 8
        && weapon->hit_kind != 9) {
        r = *forward_of(actor);
        impact_sparks(&p, 3, 8, 0, &r, &r, 0, 2.0f, 4.905000209808350f);
    }
    if (alt == 0) {
        *(int *)&r.x = weapon->damage;
        *(int *)&r.y = weapon->hit_kind;
    } else {
        *(int *)&r.x = weapon->alt_damage;
        *(int *)&r.y = weapon->alt_hit_kind;
    }
    r.z = 0.0f;
    if (hit->class_flags == 4) {
        int sound;

        if (alt == 0) {
            sound = weapon->field_21c;
        } else {
            sound = weapon->field_220;
            if (sound == 0)
                sound = weapon->field_21c;
        }
        weapon_play_impact_variant(hit, sound);
    } else {
        int sound;

        s = *position_of(hit);
        if (alt == 0 || (sound = weapon->alt_hit_sound) == 0)
            sound = weapon->hit_sound;
        weapon_play_impact(&s, sound);
    }
    actor_send_message(hit, actor, 10, (int)&r, 0);
}
