/* creature_cover_shoot 0x11af28: update of a creature shooting from its ambush point. Within 2 units of
 * the target it attacks at once. Otherwise, by boss_phase (verified from the disassembly, roles inferred):
 * 0 walk to its move target (side-step clip 230 / 231), 1 wait for the clip, 2 turn toward the target
 * when the line is blocked-free and pick the attack (clip 112 when the segment meets a type 7 actor),
 * 3 play the attack and fire on its two frames, 4 within 5 units go back to
 * CREATURE_STATE_ATTACK, else pick a point
 * beside the ambush point, 5 turn to it and walk to the ambush point, 6 wait, pause a random time and
 * idle (CREATURE_STATE_AMBUSH_COVER). Dead at health < 2 outside phases 1 and 6.
 * 2026-11-20: its empty asm (it clobbered the saved registers, to give the original's frame) dropped by the
 * owner's rule of 2026-11-19; match_check.py: NO MATCH, 676 words differ (672 with it); swap_check.py SAME
 * without it.
 */
#include "creature_update.h"
#include "actor_kind.h"
#include "collision.h"
#include "world.h"
#include "rand.h"
#include "maths.h"
#include "camera_actor.h"

#define PAD 16
typedef struct Pos4 {
    RwV3d v;
    float pad;                   /* the message may write a fourth word */
} Pos4;

/* Starts the side-step clip (230 left, 231 right of the facing axis) toward `to`, scaled to the distance. */
static void start_side_step(Creature *creature, RwV3d *self_pos, RwV3d *to, int next_phase)
{
    Actor *self = (Actor *)creature;
    RwV3d d, zero, ax;
    float dist, len;
    int clip;

    d.x = to->x - self_pos->x;
    d.y = to->y - self_pos->y;
    d.z = to->z - self_pos->z;
    zero.x = zero.y = zero.z = 0.0f;
    dist = vu0_distance(&zero, &d);
    if (creature->attach) {
        RwV3d *row = (RwV3d *)path_point_position(creature->attach);
        ax = *row;
    } else
        ax = creature->back_axis;
    clip = 230;
    if (0.0f < d.x * -ax.x + d.y * -ax.y + d.z * -ax.z)
        clip = 231;
    len = creature_clip_travel_length(creature->anim, clip);
    creature->boss_phase = next_phase;
    creature->anim->root_scale = dist / (creature->model_scale * len);
    actor_start_clip(self, clip, 0x12);
}

void creature_cover_shoot(Creature *creature)
{
    Actor *self = (Actor *)creature;
    Actor *post = creature->ambush_target;
    Pos4 me, tgt;
    RwV3d post_pos;
    struct { RwV3d v; float pad[8]; } hit;
    RwV3d *p;

    actor_send_message(self, self, MSG_AIM_POINT, (int)&me, 0);
    actor_send_message(creature->target, self, MSG_AIM_POINT, (int)&tgt, 0);
    p = post->attach ? actor_target_position(post->attach) : &post->pos;
    post_pos = *p;
    if (vu0_distance(&me.v, &tgt.v) < 2.0f)
        creature_attack_target(creature, creature->target);

    switch (creature->boss_phase) {
    case 0:
        start_side_step(creature, &me.v, &creature->move_target, 1);
        break;
    case 1:
        if (actor_clip_done(self)) {
            creature->boss_phase = 2;
            creature->anim->root_scale = 1.0f;
        }
        break;
    case 2:
        if (collision_line_hits_world(world_sections[WORLD_BASE].world, &me.v, &tgt.v)) {
            creature->attack_cache = 0;
            creature->boss_phase = 4;
        } else if (actor_turn_toward_point(self, &tgt.v, 0)) {
            Actor *blocker;
            AttackRecord *rec;

            creature->boss_phase = 3;
            blocker = actor_segment_query(self, &me.v, &tgt.v, &hit.v, 8, 1.0f);
            if (blocker && blocker->kind == KIND_CREATURE) {
                actor_start_clip(self, 0x70, 0x12);
                creature->boss_phase = 4;
            } else {
                rec = creature_attack_by_index(creature->type, creature_gun_alt_attacks, creature->anim->group, 0);
                creature->attack_cache = (int)rec;
                actor_start_clip(self, rec->clip, 0x12);
            }
        }
        break;
    case 3: {
        unsigned int frame = actor_clip_frame(self);
        unsigned int w = *(unsigned int *)((char *)creature->attack_cache + 4);
        unsigned int fa = w & 0xff, fb = (w >> 8) & 0xff;

        if (frame == fa || frame == fb)
            creature_fire(creature, frame == fa, frame == fb);
        else if (actor_clip_done(self))
            creature->boss_phase = 4;
        else
            actor_turn_toward_point(self, &tgt.v, 0);
        break;
    }
    case 4:
        if (creature->attack_cache == 0 || actor_clip_done(self)) {
            if (vu0_distance(&me.v, &tgt.v) < 5.0f) {
                creature->boss_phase = 0;
                creature->state = CREATURE_STATE_ATTACK;
            } else {
                RwV3d fwd, side;

                creature->boss_phase = 5;
                fwd.x = tgt.v.x - me.v.x;
                fwd.y = tgt.v.y - me.v.y;
                fwd.z = tgt.v.z - me.v.z;
                camera_vu0_normalize(&fwd);
                side.x = -(post_pos.z - me.v.z);
                side.y = 0.0f;
                side.z = post_pos.x - me.v.x;
                camera_vu0_normalize(&side);
                if (fwd.x * side.x + fwd.y * side.y + fwd.z * side.z < 0.0f) {
                    side.x = -side.x;
                    side.y = -side.y;
                    side.z = -side.z;
                }
                creature->move_target.x = me.v.x + side.x;
                creature->move_target.y = me.v.y + side.y;
                creature->move_target.z = me.v.z + side.z;
            }
        }
        break;
    case 5:
        if (actor_turn_toward_point(self, &creature->move_target, 0)) {
            RwV3d *spot;

            start_side_step(creature, &me.v, &post_pos, 6);
            spot = AMBUSH_POINT_DATA(post)->spot;
            if (spot)
                creature->move_target = *spot;
        }
        break;
    case 6:
        if (actor_clip_done(self)) {
            float t = rand_float_range(AMBUSH_POINT_DATA(post)->wait_min, AMBUSH_POINT_DATA(post)->wait_max);

            ACTOR_FIELD(creature, float, 0x250) = t;
            if (t < 0.5f)
                ACTOR_FIELD(creature, float, 0x250) = 0.5f;
            creature->boss_phase = 0;
            creature->anim->root_scale = 1.0f;
            creature->state = CREATURE_STATE_AMBUSH_COVER;
        }
        break;
    }
    if (creature->health < 2 && creature->boss_phase != 1 && creature->boss_phase != 6)
        creature_enter_dead_state(creature);
    /* The original's frame is 304 bytes and saves s0-s7, f20 and f21: creature_fire reaches actor_init, which
     * copies the caller's stack, so the frame size and saved registers must match (verified). */
}
