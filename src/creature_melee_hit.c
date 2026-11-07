/* creature_melee_hit 0x119b80: the creature's melee attack step (state 0x13),
 * run each update while the chosen attack record (attack_cache) plays.
 * Record words (verified from this function; roles inferred): +0 clip,
 * +4 frames (low byte the strike frame, next byte a second one, negative
 * means a ranged shot), +8 reach, +0x14 kind (6 = a lunge that does not
 * miss-check), +0x18 damage. A type 31 turns to face the target first. On
 * the strike frame it finds the two bodies' closest points; if they are
 * inside the reach and in the target's view cone it sends message 10
 * (damage); else a miss sound. At the clip's end it returns to a new
 * attack choice (state 0x13 is rewritten). Returns 1 while still swinging. */
#include "creature.h"
#include "maths.h"
#include "system.h"
#include "cone.h"

int creature_melee_hit(Creature *creature)
{
    int *rec = (int *)creature->attack_cache;
    Actor *target = creature->target;
    int upper = 0;
    Actor *link_actor = creature->link->actor;
    int frame, strike, strike2, cur_clip, hit_done = 0;
    int kind;
    /* The damage message's address is kept in the target (+0x258), so the
     * locals are laid out as the original's frame (272 bytes): the two
     * closest points at sp+0 and sp+16, the message at sp+32 (verified: the
     * checker saw the stored address differ by 0x20). */
    struct { RwV3d a; float pad_a; RwV3d b; float pad_b; int msg[3]; char frame_pad[16]; } L;

    __asm__ __volatile__("" : : "m"(L));
    if (rec != 0)
        upper = (unsigned int)(rec[0] - 0x110) < 0x1d;
    if (target == 0) {
        creature->state = 13;
        return 0;
    }
    if (creature->type == 31) {
        RwV3d *p = target->attach ? actor_target_position(target->attach) : &target->pos;

        if (!actor_turn_at_rate((Actor *)creature, p, 0, creature->armor->field_10))
            return 0;
        if (creature->health < ACTOR_FIELD(creature->weapon, int, 0x190) * 2)
            creature->state = 13;
        rec = (int *)creature->attack_cache;
    }
    if (rec[5] == 6) {
        RwV3d *p;

        if (creature->flags2 & ACTOR2_WALL_STUCK) {
            creature->state = 0x13;
            actor_start_clip((Actor *)creature, 42, 17);
            return 0;
        }
        p = target->attach ? actor_target_position(target->attach) : &target->pos;
        actor_turn_at_rate((Actor *)creature, p, 0, creature->armor->field_10);
        rec = (int *)creature->attack_cache;
    }
    strike = rec[1] & 0xff;
    strike2 = (rec[1] >> 8) & 0xff;
    if (upper)
        frame = actor_upper_clip_frame((Actor *)creature);
    else
        frame = actor_clip_frame((Actor *)creature);
    rec = (int *)creature->attack_cache;
    cur_clip = upper ? creature->anim->upper_clip : creature->anim->clip;
    if (cur_clip != rec[0]) {
        creature->state = 0x13;
        return 0;
    }
    if (frame == strike || frame == strike2 || rec[5] == 6) {
        if (creature->type == 46 && creature->weapon != 0) {
            actor_send_message(creature->weapon, (Actor *)creature, 1, 0, 0);
        } else if (rec[1] < 0) {
            creature_fire(creature, frame == strike, frame == strike2);
        } else {
            float reach;
            int in_reach = 0;

            if (rec[5] == 6) {
                reach = 2.0f;
            } else {
                reach = ((float *)rec)[2];
                if (dpcmp(fptodp(creature->model_scale), 1e-6) > 0)
                    reach = reach * creature->model_scale;
            }
            actor_closest_body_points((Actor *)creature, &L.a, target, &L.b);
            if (vu0_distance(&L.a, &L.b) < reach && actor_in_view_cone(100.0f, (Actor *)creature, target, 0))
                in_reach = 1;
            if (in_reach) {
                float factor = creature_damage_factor(creature->template_model);

                kind = rec[5];
                L.msg[1] = rec[5];
                L.msg[2] = 0;
                L.msg[0] = (int)((float)rec[6] * creature->gun_damage_scale * factor);
                actor_send_message(target, (Actor *)creature, 10, (int)L.msg, 0);
                creature->flags2 &= ~0x4000;
                hit_done = (kind == 6);
            } else {
                rec = (int *)creature->attack_cache;
                if (rec[5] != 6)
                    actor_play_sound(creature_type_table_find(creature, creature_melee_sounds), (Actor *)creature, 0, 0, 0.0f, 0.0f);
                if (frame == strike)
                    creature->flags2 |= 0x4000;
            }
        }
    }
    {
        int done = upper ? actor_upper_done((Actor *)creature) : actor_clip_done((Actor *)creature);

        if (done == 0 && !hit_done) {
            if (!upper)
                return 1;
            creature_sight(creature);
            return 1;
        }
    }
    creature_melee_cleared = 0;
    if (creature->type == 55) {
        if (creature->anim->clip == 182) {
            RwV3d *p = target->attach ? actor_target_position(target->attach) : &target->pos;

            creature->state = 0x80000005;
            creature->move_target = *p;
            creature->field_1d0 = 0x41200000;
            return 0;
        }
    }
    if (anim_clip_lookup(143, creature->anim->group) != 0 && (creature->ai_flags & 0x20)) {
        creature->ai_flags &= ~0x20;
        if (link_actor->flags2 & 0x400) {
            creature->state = 0xb8000002;
            return 0;
        }
    }
    if (creature->state == 0x8000001)
        creature_choose_attack(creature, target);
    creature->state = 0x13;
    return 0;
}
