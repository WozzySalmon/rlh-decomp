/* weapon_area_fire 0x147000: a shot that hurts everything in front of the weapon (the flamethrower / shotgun-style
 * area attack;
 * `alt` picks the alternate fire's numbers). Actors within range (lock_range) and the cone (fire_range, degrees) with a clear
 * line of sight (no wall, no door / pillar / kind 0x44 actor between) are hurt by message 10 (damage, hit_kind, 0): the full damage
 * out to alt_field_1d0, less (distance - that) x field_1a4 beyond, with the hit sound; water (kind 0x18) gets a ripple instead.
 * Then: hit_kind 10 adds a wave at the muzzle (near or far by range 10); otherwise, when nothing was hit, 10 (20 for the
 * alternate) rays with a bell-shaped spread leave sparks and a decal where they strike the world. Verified from the
 * disassembly; roles inferred. */
#include "weapon.h"
#include "actor_kind.h"
#include "attach.h"
#include "bolt.h"
#include "camera_actor.h"
#include "collision.h"
#include "creature.h"
#include "decal.h"
#include "fx.h"
#include "maths.h"
#include "rand.h"
#include "renderware.h"
#include "system.h"
#include "water.h"

/* The huge limit the line-of-sight query gets (0x7cf0bdc2 as a float; verified from the lui / ori, as in weapon_message). */
static float huge_limit(void)
{
    union { unsigned int u; float f; } c;
    c.u = 0x7cf0bdc2;
    return c.f;
}

#define POSITION(a) ((a)->attach ? actor_target_position((a)->attach) : &(a)->pos)
#define FORWARD(a) ((a)->attach ? (RwV3d *)((char *)path_point_position((a)->attach) + 0x20) : &(a)->forward)

void weapon_area_fire(Weapon *weapon, int alt, Actor *holder)
{
    Actor *a = &weapon->actor;
    RwV3d pos, end, away, fwd, *p;
    ActorQuery query;
    CreatureHit hit;
    Actor *t;
    int hit_kind, base_damage, hits;
    float range, cone, inner, falloff;

    p = POSITION(a);
    pos = *p;
    hit_kind = alt ? weapon->alt_hit_kind : weapon->hit_kind;
    hit.type = hit_kind;
    hit.joint = 0;
    range = alt ? weapon->alt_lock_range : weapon->lock_range;
    cone = alt ? weapon->alt_fire_range : weapon->fire_range;
    inner = weapon->alt_field_1d0;   /* the alternate's value, for both (verified: the load is in a delay slot of the alt test) */
    base_damage = alt ? weapon->alt_damage : weapon->damage;
    falloff = alt ? weapon->alt_field_1d4 : weapon->field_1a4;
    fwd = *FORWARD(a);
    end.x = pos.x + range * fwd.x;
    end.y = pos.y + range * fwd.y;
    end.z = pos.z + range * fwd.z;
    away.x = -fwd.x;
    away.y = -fwd.y;
    away.z = -fwd.z;
    hits = 0;
    actor_query_init_ret(&query, (int)a, &pos, range, cone);
    actor_query_set_filter(&query, 0x24);
    actor_query_set_options(&query, 1);
    if (holder)
        actor_query_set_field_44(&query, holder);
    while ((t = actor_query_iterate(&query)) != 0) {
        RwV3d target, point;
        Actor *blocker;
        float dist;

        target = *POSITION(t);
        if (target.y < pos.y) {
            float top = target.y + t->height;

            target.y = top < pos.y ? top : pos.y;
        }
        if (!collision_line_clear(&target, &pos))
            continue;
        blocker = actor_segment_query(huge_limit(), 0, POSITION(a), POSITION(t), &point, 56);
        if (blocker && blocker != t && (blocker->kind == KIND_DOOR || blocker->kind == KIND_WATER || blocker->kind == KIND_INVISIBLE_DOOR))
            continue;
        dist = vu0_distance(&pos, &target);
        if (t->kind == KIND_WATER && water_segment_test(t, &pos, &end, &point)) {
            float strength;

            if (dist < inner) {
                strength = 2.0f;
            } else {
                strength = 1.0f - (dist - inner) / (range - inner);
                strength = strength + strength;
            }
            water_shot_ripple(t, &point, strength);
        } else {
            if (dist <= inner)
                hit.damage = base_damage;
            else
                hit.damage = (unsigned int)((float)base_damage - (dist - inner) * falloff);
            if (hit.damage > 0) {
                if (t->class_flags == 4) {
                    int sound = alt ? weapon->field_220 : weapon->field_21c;

                    if (alt && sound == 0)
                        sound = weapon->field_21c;
                    weapon_play_impact_variant(t, sound);
                } else {
                    RwV3d where = *POSITION(t);
                    int sound = weapon->hit_sound;

                    if (alt && weapon->alt_hit_sound)
                        sound = weapon->alt_hit_sound;
                    weapon_play_impact(&where, sound);
                }
                actor_send_message(t, a, MSG_HIT, (int)&hit, 0);
            }
        }
        hits++;
    }
    if (hit_kind == 10) {
        RwMatrix src, wave, rows;
        RwV3d muzzle;

        src = *(a->attach ? path_point_position(a->attach) : (RwMatrix *)&a->right);
        weapon_muzzle_position(weapon, &muzzle);
        rows.right = wave_rows[0].v;
        rows.up = wave_rows[1].v;
        rows.at = wave_rows[2].v;
        rows.pos.x = 0.0f; rows.pos.y = 0.0f; rows.pos.z = 0.0f;
        rows.flags = 0x20003;   /* the original ORs it into stack the checker clears (verified) */
        wave = src;
        wave.pos = muzzle;
        RwMatrixMultiply(&wave, &rows, &wave);
        if (10.0f <= range) {
            if (!alt)
                wave_add_far(&wave);
            else
                wave_add_far_alt(&wave);
        } else {
            if (!alt)
                wave_add_near(&wave);
            else
                wave_add_near_alt(&wave);
        }
    } else if (hits == 0) {
        RwV3d dirvec, muzzle;
        int n, i;
        float spread;

        fwd = *FORWARD(a);
        n = alt ? 20 : 10;
        dirvec.x = range * fwd.x;
        dirvec.y = range * fwd.y;
        dirvec.z = range * fwd.z;
        muzzle = dirvec;
        spread = weapon->lock_range *
                 sin_table[(int)((((alt ? weapon->alt_fire_range : weapon->fire_range) * 0.25f) * 2048.0f) / 360.0f) & 0x7ff];
        weapon_muzzle_position(weapon, &muzzle);
        for (i = 0; i < n; i++) {
            RwV3d from, to, point, normal;
            float fraction;
            int surface_word, kind;
            unsigned char colour[4];
            float size;

            from = muzzle;
            to.x = muzzle.x + dirvec.x;
            to.y = muzzle.y + dirvec.y;
            to.z = muzzle.z + dirvec.z;
            to.x = to.x + rand_bell() * spread;
            to.y = to.y + rand_bell() * spread;
            to.z = to.z + rand_bell() * spread;
            surface_word = 0;
            if (!collision_trace_ray_surface(&from, &to, &point, &normal, &fraction, &surface_word, 0, actor_target_index(a)))
                continue;
            kind = hit_surface_word((int *)surface_word);
            if (kind == 3 || kind == 0)
                continue;
            memset(colour, 0, 4);
            colour[3] = 255;
            if (kind == 2) {
                colour[2] = 255;
                colour[3] = 32;
                colour[0] = 255;
                colour[1] = 255;
            }
            impact_sparks(&point, 2, 40, colour, 0, 0, 1, 0.5f, 0.9810000658035278f);
            size = (rand_bell() * 0.5f + 1.0f) * 0.02500000037252903f;
            if (kind == 2) {
                size = size + size;
                colour[3] = 64;
            }
            decal_add(&point, (weapon->mode_flags & 0x100) ? 6 : 10, &normal, colour, 0, size);
        }
    }
}
