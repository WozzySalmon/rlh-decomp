/* creature_sight 0x118228: a creature that has a target and sees it (per
 * update, after creature_chase_check says so). It closes in, keeps its
 * distance, strafes, picks attacks, dodges and jumps by the type's AI flags
 * (AiInfo.flags; bit 31 = the melee-and-ranged form). Returns nonzero when
 * the creature has an attack ready (the target answered message 0x49, or an
 * attack was just chosen); 0 otherwise. Written from the disassembly;
 * the roles of the individual branches are inferred. */
#include "creature.h"
#include "npc.h"
#include "maths.h"
#include "system.h"
#include "spline.h"

Actor *actor_find_target(Creature *creature, int cls, Actor *prefer, int flag, float angle, float range);   /* 0x196048 */

static void unit_vector(RwV3d *v)
{
    float t[4] __attribute__((aligned(16)));

    t[0] = v->x; t[1] = v->y; t[2] = v->z; t[3] = 0.0f;
    __asm__ __volatile__(
        "lqc2 $vf5, %0\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vrsqrt Q, $vf0w, $vf4x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz $vf5, $vf5, Q\n\t"
        "vnop\n\t"
        "sqc2 $vf5, %0\n\t"
        : "+m"(t));
    v->x = t[0]; v->y = t[1]; v->z = t[2];
}

#define ATTACK_WORD4(attack) (((int *)(attack))[1])
#define ATTACK_WORD14(attack) (((int *)(attack))[5])
#define ATTACK_REACH(attack) (((float *)(attack))[2])
#define CREATURE_TIMER_250(c) ACTOR_FIELD(c, float, 0x250)


int creature_sight(Creature *creature)
{
    Actor *self = (Actor *)creature;
    Actor *target = creature->target;
    AiRecord *rec = (AiRecord *)creature->link;
    AiInfo *info = rec->info;
    RwV3d mine, tv, v, side, *p;
    float reply, reach, dist, margin, speed, jump, radius;
    int answered, answered2, asw, moved, mode, near_attack, flags, ai;
    Actor *blocker;
    AttackRecord *cache, *found;

    if (!creature_chase_check(creature))
        return 0;
    p = self->attach ? actor_target_position(self->attach) : &self->pos;
    mine = *p;
    p = target->attach ? actor_target_position(target->attach) : &target->pos;
    tv = *p;
    creature->route_node = 0;
    creature->ai_flags |= 1;
    reply = 0.0f;
    if (creature->flags & 0x40000) {
        if (3.0f < mine.y - tv.y || creature->type != 28) {
            margin = creature->armor->field_08 * 0.25f * 30.0f;
            jump = jump_speed_for_distance(mine.y, tv.y, margin);
            speed = jump * 30.0f;
            if (!actor_close_in_on_target(self, target, speed * creature->armor->field_08, 0.0f, 2))
                return 0;
            if (dpcmp((double)creature_fully_alert(creature), 1e-6) > 0)
                actor_start_idle(self);
            if (!actor_turn_toward_point(self, &tv, 0))
                return 0;
            v.x = (tv.x - mine.x) / speed;
            v.y = -margin * 0.033333335f;
            v.z = (tv.z - mine.z) / speed;
            creature_jump_start(creature, &v);
            return 0;
        }
    }
    reply = 0.0f;
    actor_send_message(target, self, 0x39, (int)&reply, 0);
    cache = (AttackRecord *)creature->attack_cache;
    near_attack = 0;
    if (cache == 0) {
        reach = (float)(unsigned int)creature->field_194;
        radius = (float)(unsigned int)creature->field_198 * reply;
        if (reach < radius)
            reach = radius;
    } else {
        reach = ATTACK_REACH(cache);
        near_attack = (unsigned int)(cache->clip - 0x110) < 0x1d;
        if (dpcmp(fptodp(creature->model_scale), 1e-6) > 0)
            reach *= creature->model_scale;
        if ((creature->flags & 0x40000) && creature->type == 28 && mine.y - tv.y < 3.0f) {
            actor_body_point_at_height(&v, target, &mine);
            tv.x = v.x;
            tv.y = v.y;
            tv.z = v.z;
            reach = vu0_sqrt(reach * reach - (mine.y - v.y) * (mine.y - v.y));
        }
    }
    actor_body_point_at_height(&v, self, &tv);
    mode = 1;
    dist = vu0_distance(&v, &tv);
    flags = info->flags;
    if ((int)flags < 0) {
        if ((flags & 0x1f) == 2 && rec->word_0c != -1)
            margin = (creature->anim->clip == 43) ? 6.9f : 5.0f;
        else
            margin = 0.0f;
        if (!(dist <= reach) || !(reply < 1.0f)) {
            if (flags & 0x1000) {
                mode = 2;
            } else {
                int lookup = 0;

                if (reply == 2.0f) {
                    lookup = 1;
                } else if (creature_fully_alert(creature) && reach < dist) {
                    lookup = 1;
                } else if (reach * 1.5f < dist) {
                    lookup = 1;
                } else if (creature->ai_flags & 0x40) {
                    lookup = 1;
                }
                if (lookup && anim_clip_lookup(42, creature->anim->group))
                    mode = 2;
            }
        } else {
            if ((unsigned int)(creature->anim->clip - 41) < 2) {
                if (flags & 0x80)
                    creature_set_clip(creature, 0xa9, 0x11);
                else
                    actor_start_idle(self);
            }
            mode = 0;
        }
        if ((flags & 0x10) && body_collides(self) && creature->anim->upper_playing == 0
            && CREATURE_TIMER_250(creature) <= 0.0f
            && fpu_abs(dist - creature->model_scale * 3.0f) <= 0.2f
            && actor_in_view_cone(5.0f, self, target, 0)
            && (actor_send_message(target, self, 0x49, (int)&asw, 0), asw != 0)
            && (found = creature_pick_attack(creature->type, creature_attacks_upper_body, creature->anim->group)) != 0) {
            AnimState *anim = creature->anim;

            if (anim->upper_playing != 0 && !(anim->upper_mode & 0x100))
                actor_start_clip(self, anim->upper_clip, 0x100);
            creature->attack_cache = (int)found;
            CREATURE_TIMER_250(creature) = 3.0f;
            return 1;
        }
        if (creature->flags2 & 0x100000) {
            RwV3d *fwd;

            side.x = tv.x - mine.x;
            side.y = tv.y - mine.y;
            side.z = tv.z - mine.z;
            fwd = self->attach ? (RwV3d *)((char *)path_point_position(self->attach) + 0x20) : &self->forward;
            unit_vector(&side);
            if (0.707f < side.x * fwd->x + side.y * fwd->y + side.z * fwd->z) {
                actor_step_run_clip(self, 42, creature->armor->field_08);
                creature->flags2 |= 0x200000;
                return 0;
            }
        }
        ai = creature->ai_flags;
        if (!(ai & 6) || mode != 2 || reply != 2.0f) {
            if (!(ai & 0x180)) {
                if (mode == 2 && (info->flags & 0x1080) == 0x1080)
                    creature_set_clip(creature, 42, 0x51);
                moved = actor_close_in_on_target(self, target, reach, margin, mode);
            } else {
                side.y = 0.0f;
                side.z = 0.0f;
                side.x = (ai & 0x80) ? -reach : reach;
                side.x = side.x * 0.75f;
                moved = actor_move_to_side_of_target(self, target, &side, mode, 0.1f);
            }
        } else {
            side.y = 0.0f;
            side.z = 0.0f;
            side.x = (ai & 4) ? reach : -reach;
            side.x = side.x * 0.9f;
            if (!actor_move_to_side_of_target(self, target, &side, 2, 0.1f))
                moved = 0;
            else
                moved = actor_close_in_on_target(self, target, reach, margin, 2);
        }
        if (moved && creature->attack_cache != 0) {
            if (ATTACK_WORD4(creature->attack_cache) < 0) {
                if (creature->weapon == 0) {
                    moved = 0;
                } else {
                    actor_send_message(creature->weapon, self, 0x49, (int)&answered2, 0);
                    if (answered2 == 0) {
                        int clip = creature->anim->clip;

                        moved = 0;
                        if (clip == 153)
                            actor_start_clip(self, 1, 0x11);
                        else if (clip == 54)
                            actor_start_clip(self, 155, 0x11);
                    }
                }
            } else {
                actor_closest_body_points(self, &side, target, &tv);
                if (fpu_abs(tv.y - side.y) > 0.5f) {
                    creature->state = 0xd;
                    creature->target = 0;
                    moved = 0;
                    creature->ai_flags &= ~0x11u;
                }
            }
        }
    } else {
        if (dpcmp(fptodp(creature_alert_level(creature)), 1e-6) > 0)
            actor_start_idle(self);
        found = (AttackRecord *)actor_find_target(creature, 3, 0, AIINFO_FIELD_14(info), creature->armor->field_20, reach + 2.0f);
        if (found && (Actor *)found != creature->target)
            creature_attack_target(creature, (Actor *)found);
        if (reach * 1.1f < dist && ATTACK_WORD4(creature->attack_cache) >= 0) {
            moved = actor_look_at_actor(self, target, 60.0f);
        } else {
            moved = actor_close_in_on_target(self, target, reach, 0.0f, 0);
            if (moved)
                actor_start_idle(self);
        }
        if (moved) {
            moved = dist < reach;
            if (!moved && (info->flags & 2) && 2.0f <= dist && creature->attack_cache != 0
                && ATTACK_WORD4(creature->attack_cache) >= 0)
                creature->attack_cache = (int)creature_pick_attack(creature->type, creature_attacks_ranged, creature->anim->group);
        }
    }
    answered = 0;
    if (!moved) {
        if ((info->flags & 3) == 3 && creature->attack_cache != 0) {
            if (ATTACK_WORD4(creature->attack_cache) < 0) {
                if (rec->word_0c > 0 && dist <= 5.0f) {
                    found = creature_pick_attack(creature->type, creature_attacks_fallback, creature->anim->group);
                    if (found)
                        creature->attack_cache = (int)found;
                }
            } else if (rec->word_0c > 0 && 5.0f < dist) {
                found = creature_pick_attack(creature->type, creature_attacks_ranged, creature->anim->group);
                if (found)
                    creature->attack_cache = (int)found;
            }
        }
        goto tail;
    }
    /* moved: the creature is where it wants to be. */
    if (creature->ai_flags & 0x180) {
        creature->field_260 = 0.0f;
    } else {
        if (mode != 0 && !actor_close_in_on_target(self, target, reach, 0.0f, 0))
            return 0;
        if (reply < 2.0f && 1.0f <= reply) {
            if (1.0f < creature->field_260) {
                int clip;

                creature->field_260 = 0.0f;
                if (creature->type == 26 && !actor_in_view_cone(5.0f, self, target, 0)) {
                    actor_close_in_on_target(self, target, 0.0f, 0.0f, 1);
                    if (creature->attack_cache == 0)
                        return 0;
                    if (ATTACK_WORD14(creature->attack_cache) == 6)
                        return 0;
                    found = creature_pick_attack(creature->type, creature_attacks_approach, creature->anim->group);
                    if (found) {
                        creature->attack_cache = (int)found;
                        return 1;
                    }
                    return 0;
                }
                clip = creature->anim->clip;
                if (clip == 1 || clip == 54 || clip == 153 || clip == 155) {
                    /* already in a clip that fits */
                } else if (clip == 112) {
                    /* likewise */
                } else if (creature->attack_cache == 0 || ATTACK_WORD14(creature->attack_cache) != 6) {
                    actor_start_clip(self, 1, 0x11);
                }
            } else if (creature->anim->upper_playing != 0) {
                creature->field_260 = creature->field_260 + 0.033333335f;
            }
        }
    }
    blocker = 0;
    if (creature->type == 31 || ((info->flags & 2) && 5.0f < dist))
        answered = 1;
    else
        actor_send_message(target, self, 0x49, (int)&answered, (void *)&blocker);
    if (answered == 0) {
        if (blocker == 0 || blocker == self)
            return 0;
        if (creature->flags2 & 0x20000000)
            return 0;
        if (rand_short() & 1) {
            if (anim_clip_lookup(0x70, creature->anim->group))
                actor_start_clip(self, 0x70, 0x12);
            actor_send_message(blocker, self, 0x4b, 0, 0);
        } else {
            if (!(info->flags & 0x200))
                return 0;
            if (!(CREATURE_TIMER_250(creature) <= 0.0f))
                return 0;
            if (creature->state & 0x10000000)
                return 0;
            if (!creature_dodge(creature, creature->target))
                return 0;
        }
        creature->flags2 |= 0x20000000;
        return 0;
    }
tail:
    creature->flags2 &= ~0x20000000u;
    creature->ai_flags &= ~0x40u;
    if ((int)info->flags >= 0)
        return answered;
    if (answered != 0)
        return answered;
    if (creature->attack_cache == 0)
        return answered;
    if (ATTACK_WORD14(creature->attack_cache) == 6)
        return answered;
    if (near_attack)
        return 0;
    if (reply < 1.0f)
        return answered;
    if (reach < dist) {
        found = creature_pick_attack(creature->type, creature_attacks_approach, creature->anim->group);
        if (found)
            creature->attack_cache = (int)found;
    }
    return answered;
}
