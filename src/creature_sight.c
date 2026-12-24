/* creature_sight 0x118228: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since its frame is
 * scoped 16-byte vectors with inline helpers, everything after the first check sits in its if, and each attack
 * picked has a variable of its own, and it is built as C++).
 * A creature that has a target and sees it (per update, after creature_chase_check says so). It closes in, keeps its
 * distance, strafes, picks attacks, dodges and jumps by the type's AI flags (AiInfo.flags; bit 31 = the
 * melee-and-ranged form). Returns nonzero when the creature has an attack ready (the target answered message 0x49,
 * or an attack was just chosen); 0 otherwise. Written from the disassembly; the roles of the individual branches are
 * inferred. */
#define BUILT_AS_CXX
#include "cone.h"
#include "creature.h"
#include "npc.h"
#include "maths.h"
#include "system.h"
#include "spline.h"
#include "rand.h"


/* A vector as the original keeps one: 16 bytes, the last word unused (inferred: the frame's slots, the actor's fields). */
typedef struct { RwV3d v; float unused; } __attribute__((aligned(16))) PaddedVec;

static __inline__ void copy_vec3(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void set_vec3(RwV3d *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void sub_vec3(RwV3d *dst, RwV3d *a, RwV3d *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    dst->x = x;
    dst->y = y;
    dst->z = z;
}

/* The distance between two points, each copied first. */
static __inline__ float point_distance(RwV3d *p, RwV3d *q)
{
    RwV3d a;
    RwV3d b;

    copy_vec3(&a, p);
    copy_vec3(&b, q);
    return vec3_distance_inline(&a, &b);
}

/* o = the forward axis of the actor's matrix, or of what it is attached to. */
static __inline__ void actor_forward(RwV3d *o, Actor *a)
{
    if (a->attach)
        copy_vec3(o, &((RwMatrix *)path_point_position(a->attach))->at);
    else
        copy_vec3(o, &a->forward);
}

#define POSITION(a) ((a)->attach ? actor_target_position((a)->attach) : &(a)->pos)

/* The creature's data block at actor +0x168, only the words this function reads. */
typedef struct SightData {
    char unknown_00[0x2c];
    unsigned int near_range;     /* +0x2c (+0x194) */
    unsigned int far_range;      /* +0x30 (+0x198) times the target's speed */
    char unknown_34[0x28];
    AttackRecord *attack;        /* +0x5c (+0x1c4) */
    char unknown_60[0x14];
    Actor *weapon;               /* +0x74 (+0x1dc) */
    char unknown_78[0x58];
    unsigned int ai_flags;       /* +0xd0 (+0x238) */
    char unknown_d4[0x10];
    AiRecord *ai;                /* +0xe4 (+0x24c) */
    float wait;                  /* +0xe8 (+0x250) */
    char unknown_ec[0x0c];
    float pause;                 /* +0xf8 (+0x260) */
} SightData;

#define ATTACK_WORD4(attack) (((int *)(attack))[1])
#define ATTACK_WORD14(attack) (((int *)(attack))[5])
#define ATTACK_REACH(attack) (((float *)(attack))[2])
#define PICK(table) creature_pick_attack(creature->type, table, creature->anim->group)

int creature_sight(Creature *creature)
{
    Actor *self = (Actor *)creature;
    SightData *data = (SightData *)ACTOR_DATA(creature);
    Actor *target = creature->target;
    AiInfo *info = data->ai->info;
    PaddedVec mine;
    PaddedVec at;
    PaddedVec point;
    float reply;
    float reach;
    float distance;
    int near_attack;
    int mode;
    int moved;
    int answered;

    if (creature_chase_check(creature)) {
        copy_vec3(&mine.v, POSITION(self));
        copy_vec3(&at.v, POSITION(target));
        creature->route_node = 0;
        data->ai_flags |= 1;
        if ((creature->flags & 0x40000) && (3.0f < mine.v.y - at.v.y || creature->type != 28)) {
            float rise = creature->armor->field_08 * 0.25f * 30.0f;
            float speed = jump_speed_for_distance(mine.v.y, at.v.y, rise) * 30.0f;

            if (!actor_close_in_on_target(self, target, speed * creature->armor->field_08, 2, 0.0f))
                return 0;
            if ((double)creature_fully_alert(creature) > 1e-6)
                actor_start_idle(self);
            if (actor_turn_toward_point(self, &at.v, 0)) {
                point.v.x = (at.v.x - mine.v.x) / speed;
                point.v.y = -rise * 0.033333335f;
                point.v.z = (at.v.z - mine.v.z) / speed;
                creature_jump_start(creature, &point.v);
            }
            return 0;
        }
        reply = 0.0f;
        actor_send_message(target, self, MSG_MOVE_SPEED, (int)&reply, 0);
        near_attack = 0;
        if (data->attack) {
            int jumper = 28;     /* the kind that jumps; set before the scale's test (verified: the register's place) */

            if (data->attack->clip >= 0x110 && data->attack->clip < 0x12d)
                near_attack = 1;
            reach = ATTACK_REACH(data->attack);
            if ((double)creature->model_scale > 1e-6)
                reach *= creature->model_scale;
            if ((creature->flags & 0x40000) && creature->type == jumper && mine.v.y - at.v.y < 3.0f) {
                actor_body_point_at_height(&point.v, target, &mine.v);
                copy_vec3(&at.v, &point.v);
                reach = vu0_sqrt(reach * reach - (mine.v.y - point.v.y) * (mine.v.y - point.v.y));
            }
        } else {
            float chase;

            reach = (float)data->near_range;
            chase = (float)data->far_range;
            chase *= reply;
            if (reach < chase)
                reach = chase;
        }
        actor_body_point_at_height(&point.v, self, &at.v);
        mode = 1;
        distance = point_distance(&point.v, &at.v);
        if ((int)info->flags >= 0) {
            if ((double)creature_alert_level(creature) > 1e-6)
                actor_start_idle(self);
            {
                Actor *other = actor_find_target((Actor *)creature, 3, 0, AIINFO_FIELD_14(info), creature->armor->field_20, reach + 2.0f);

                if (other && other != creature->target)
                    creature_attack_target(creature, other);
            }
            if (reach * 1.1f < distance && ATTACK_WORD4(data->attack) >= 0) {
                moved = actor_look_at_actor(self, target, 60.0f);
            } else {
                moved = actor_close_in_on_target(self, target, reach, 0, 0.0f);
                if (moved)
                    actor_start_idle(self);
            }
            if (moved) {
                moved = distance < reach;
                if (!moved && (info->flags & 2) && 2.0f <= distance && data->attack && ATTACK_WORD4(data->attack) >= 0)
                    data->attack = PICK(creature_attacks_ranged);
            }
        } else {
            float margin;

            if ((info->flags & 0x1f) == 2 && data->ai->word_0c != -1) {
                margin = 5.0f;
                if (creature->anim->clip == 43)
                    margin = 6.9f;
            } else {
                margin = 0.0f;
            }
            if (distance <= reach && reply < 1.0f) {
                if ((unsigned int)(creature->anim->clip - 41) < 2) {
                    if (info->flags & 0x80)
                        creature_set_clip(creature, 0xa9, 0x11);
                    else
                        actor_start_idle(self);
                }
                mode = 0;
            } else if (info->flags & 0x1000) {
                mode = 2;
            } else if (reply == 2.0f || (creature_fully_alert(creature) && reach < distance) || reach * 1.5f < distance
                       || (data->ai_flags & 0x40)) {
                if (anim_clip_lookup(42, creature->anim->group))
                    mode = 2;
            }
            if ((info->flags & 0x10) && body_collides(self) && !creature->anim->upper_playing && data->wait <= 0.0f
                && __builtin_fabsf(distance - creature->model_scale * 3.0f) <= 0.2f && actor_in_view_cone(self, target, 5.0f, 0)) {
                int ready;

                actor_send_message(target, self, 0x49, (int)&ready, 0);
                if (ready) {
                    AttackRecord *found = PICK(creature_attacks_upper_body);

                    if (found) {
                        if (creature->anim->upper_playing && !(creature->anim->upper_mode & 0x100))
                            actor_start_clip(self, creature->anim->upper_clip, 0x100);
                        data->attack = found;
                        data->wait = 3.0f;
                        return 1;
                    }
                }
            }
            if (creature->flags2 & 0x100000) {
                PaddedVec way;
                PaddedVec forward;

                sub_vec3(&way.v, &at.v, &mine.v);
                actor_forward(&forward.v, self);
                vec3_normalize_inline(&way.v);
                if (0.707f < way.v.x * forward.v.x + way.v.y * forward.v.y + way.v.z * forward.v.z) {
                    actor_step_run_clip(self, 42, creature->armor->field_08);
                    creature->flags2 |= 0x200000;
                    return 0;
                }
            }
            if ((data->ai_flags & 6) && mode == 2 && reply == 2.0f) {
                PaddedVec offset;

                set_vec3(&offset.v, 0.0f, 0.0f, 0.0f);
                if (data->ai_flags & 4)
                    offset.v.x = reach * 0.9f;
                else
                    offset.v.x = -reach * 0.9f;
                if (actor_move_to_side_of_target(self, target, &offset.v, mode, 0.1f))
                    moved = actor_close_in_on_target(self, target, reach, mode, margin);
                else
                    moved = 0;
            } else if (data->ai_flags & 0x180) {
                PaddedVec offset;

                set_vec3(&offset.v, 0.0f, 0.0f, 0.0f);
                if (data->ai_flags & 0x80)
                    offset.v.x = -reach * 0.75f;
                else
                    offset.v.x = reach * 0.75f;
                moved = actor_move_to_side_of_target(self, target, &offset.v, mode, 0.1f);
            } else {
                if (mode == 2 && (info->flags & 0x1080) == 0x1080)
                    creature_set_clip(creature, 42, 0x51);
                moved = actor_close_in_on_target(self, target, reach, mode, margin);
            }
            if (moved && data->attack) {
                if (ATTACK_WORD4(data->attack) < 0) {
                    if (data->weapon) {
                        int ready;

                        actor_send_message(data->weapon, self, 0x49, (int)&ready, 0);
                        if (!ready) {
                            moved = 0;
                            if (creature->anim->clip == 153)
                                actor_start_clip(self, 1, 0x11);
                            else if (creature->anim->clip == 54)
                                actor_start_clip(self, 155, 0x11);
                        }
                    } else {
                        moved = 0;
                    }
                } else {
                    PaddedVec near;

                    actor_closest_body_points(self, &near.v, target, &at.v);
                    if (__builtin_fabsf(at.v.y - near.v.y) > 0.5f) {
                        creature->state = CREATURE_STATE_IDLE;
                        creature->target = 0;
                        moved = 0;
                        data->ai_flags &= 0xffffffee;
                    }
                }
            }
        }
        answered = 0;
        if (moved) {
            PaddedVec level;

            /* the target's place at the creature's height; nothing reads it (verified) */
            copy_vec3(&level.v, POSITION(target));
            level.v.y = POSITION(self)->y;
            if (!(data->ai_flags & 0x180)) {
                if (mode && !actor_close_in_on_target(self, target, reach, 0, 0.0f))
                    return 0;
                if (reply < 2.0f && 1.0f <= reply) {
                    if (1.0f < data->pause) {
                        data->pause = 0.0f;
                        if (creature->type == 26 && !actor_in_view_cone(self, target, 5.0f, 0)) {
                            actor_close_in_on_target(self, target, 0.0f, 1, 0.0f);
                            if (data->attack && ATTACK_WORD14(data->attack) != 6) {
                                AttackRecord *found = PICK(creature_attacks_approach);
                                if (found) {
                                    data->attack = found;
                                    return 1;
                                }
                            }
                            return 0;
                        }
                        if (creature->anim->clip != 1 && creature->anim->clip != 54 && creature->anim->clip != 153
                            && creature->anim->clip != 155 && creature->anim->clip != 112
                            && (!data->attack || ATTACK_WORD14(data->attack) != 6))
                            actor_start_clip(self, 1, 0x11);
                    } else if (creature->anim->upper_playing) {
                        data->pause += 0.033333335f;
                    }
                }
            } else {
                data->pause = 0.0f;
            }
            {
                Actor *blocker = 0;

                if (creature->type == 31 || ((info->flags & 2) && 5.0f < distance))
                    answered = 1;
                else
                    actor_send_message(target, self, 0x49, (int)&answered, (void *)&blocker);
                if (!answered) {
                    if (blocker && blocker != self && !(creature->flags2 & 0x20000000)) {
                        if (rand_short() & 1) {
                            if (anim_clip_lookup(0x70, creature->anim->group))
                                actor_start_clip(self, 0x70, 0x12);
                            actor_send_message(blocker, self, 0x4b, 0, 0);
                            creature->flags2 |= 0x20000000;
                        } else if ((info->flags & 0x200) && data->wait <= 0.0f && !(creature->state & CREATURE_STATE_UNINTERRUPTIBLE)
                                   && creature_dodge(creature, creature->target)) {
                            creature->flags2 |= 0x20000000;
                        }
                    }
                    return 0;
                }
            }
        } else if ((info->flags & 3) == 3 && data->attack) {
            AiRecord *ai = data->ai;

            if (ATTACK_WORD4(data->attack) >= 0) {
                if (ai->word_0c > 0 && 5.0f < distance) {
                    AttackRecord *found = PICK(creature_attacks_ranged);
                    if (found)
                        data->attack = found;
                }
            } else if (ai->word_0c > 0 && distance <= 5.0f) {
                AttackRecord *found = PICK(creature_attacks_fallback);
                if (found)
                    data->attack = found;
            }
        }
        creature->flags2 &= 0xdfffffff;
        data->ai_flags &= 0xffffffbf;
        if ((int)info->flags < 0 && !answered && data->attack && ATTACK_WORD14(data->attack) != 6) {
            if (!near_attack && 1.0f <= reply && reach < distance) {
                AttackRecord *found = PICK(creature_attacks_approach);
                if (found)
                    data->attack = found;
            }
        }
        return answered;
    }
    return 0;
}
