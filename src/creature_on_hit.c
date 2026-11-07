/* creature_on_hit 0x11f6a8: a creature's reaction to a hit (message 10): the
 * damage and its blood or sparks by hit type, the flee / dodge rolls, the
 * knock-down or light-hit clip, the death (boss bar, gibs, model swap,
 * dead state) and last the turn on a player or NPC that hit it. */
#include "creature.h"
#include "attach.h"
#include "fx.h"
#include "item.h"

#define STATE_KNOCKED      0x8000008
#define STATE_SIDE_HIT     0x8000027
#define STATE_HIT_FALL     0x1800000b
#define STATE_LIGHT_HIT    0x8000010
#define STATE_STAGGER      0x8000026
#define STATE_FLEE         0x18000003
#define STATE_DODGE        0x98000000
#define STATE_ALERT        0x8000001

/* Creature fields the header keeps as ints, used as floats here. */
#define FLOAT_FIELD(x) (*(float *)&(x))

int actor_joint_world_position(Actor *actor, int joint, RwV3d *out);   /* 0x1908b8 */
int actor_take_damage(Actor *actor, Actor *source, int amount, int type);   /* 0x192eb0 */
void impact_sparks(RwV3d *position, int a1, int count, unsigned char *colour, RwV3d *normal, RwV3d *direction, int a6, float f12, float f13);   /* 0x1c43f0 */
void impact_spray(float speed, RwV3d *position, RwV3d *velocity, int count);   /* 0x1c30f8 (args inferred) */
int creature_start_hit_clip(Creature *creature);   /* 0x1161f0 */
float atan2f(float y, float x);
void boss_health_bar_set(int value);   /* 0x16fc78 */
void boss_health_bar_set_max(int value);   /* 0x16fc80 */
void creature_death_blast(Creature *creature);   /* 0x11f028 */
void actor_spawn_gib_burst(float scale, Actor *actor, RwV3d *position, int count);   /* 0x18d850 */
int actor_play_sound(int sound, Actor *actor, int a2, int a3, float f12, float f13);
void creature_call_for_help(Creature *creature, Actor *blame);   /* 0x11ee28 (args inferred) */
float rand_float_range(float low, float high);
void creature_play_alert_clip(Creature *creature, int clip);   /* 0x117290 */
int creature_light_hit_clip(Creature *creature);   /* 0x1161c8 */
int creature_side_hit_clip(Creature *creature, Actor *attacker);   /* 0x116218 */
int creature_is_down(Creature *creature);   /* 0x116790 */
RwV3d *actor_body_point_at_height(RwV3d *out, Actor *actor, RwV3d *point);   /* 0x194350 */
float collision_floor_height_below(RwV3d *p, int *hit, float distance);   /* 0x1a7b98 */
float jump_speed_for_distance(float y0, float y1, float speed);   /* 0x1168e8 */

/* The unit vector of *v on VU0 (lqc2, vmul, vaddy/vaddz, vrsqrt, vmulq);
 * the original inlines it (verified). */
static __inline__ void hit_normalize(RwV3d *v)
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

/* An actor's position: its attachment's target position, else its own. */
static RwV3d *position_of(Actor *actor)
{
    return actor->attach ? actor_target_position(actor->attach) : &actor->pos;
}

/* An actor's forward axis: the attachment's world matrix row +0x20, else
 * its own at +0x80. */
static RwV3d *forward_of(Actor *actor)
{
    return actor->attach ? (RwV3d *)((char *)path_point_position(actor->attach) + 0x20) : &actor->forward;
}

/* The turn (a short) that points the creature away from or toward the
 * hitter's facing: the angle of the hitter's flat forward axis in 2048ths
 * of a turn plus 0x600, negated when the two forward axes agree. */
static short turn_from_hit(Creature *creature, Actor *source)
{
    RwV3d flat;
    RwV3d *c, *s;
    float a, dot;
    short turn;

    flat = *forward_of(source);
    flat.y = 0.0f;
    hit_normalize(&flat);
    a = atan2f(flat.x, flat.z);
    turn = (short)((int)((a * 2048.0f) / 6.2831855f) + 0x600);
    c = forward_of((Actor *)creature);
    s = forward_of(source);
    dot = c->x * s->x;
    dot = dot + c->y * s->y;
    dot = dot + c->z * s->z;
    if (0.0f <= dot)
        turn = (short)-turn;
    return turn;
}

/* A launch for a creature thrown off the ground: the hitter's forward
 * axis, flattened, scaled by `push` over the speed that reaches the floor. */
static void launch_away(Creature *creature, Actor *source, float push)
{
    RwV3d v, p;
    float floor_y, speed, k;

    v = *forward_of(source);
    p = *position_of((Actor *)creature);
    floor_y = collision_floor_height_below(&p, 0, 10.0f);
    speed = jump_speed_for_distance(p.y, floor_y, 0.0f);
    k = push / (speed * 30.0f);
    v.z = v.z * k;
    v.x = v.x * k;
    v.y = k * 0.0f;
    creature_jump_start(creature, &v);
}

void creature_on_hit(Creature *creature, Actor *source, CreatureHit *hit)
{
    RwV3d joint_pos;             /* where the hit landed */
    RwV3d dir;                   /* unit vector from there to the hitter */
    RwV3d scratch;
    Actor *blame;                /* the actor the hit is blamed on */
    Actor *behaviour;            /* creature->link->actor: the AI type's record (its flags2 word holds its flags) */
    int joint;
    int taken;
    int clip;
    int rolled;
    float health_ratio;
    float f;
    RwV3d *p;

    creature->last_hit_type = hit->type;
    if (creature->field_16c == -1 && creature->field_184 > 1000u)
        return;
    if ((creature->flags2 & 0x10004) == 0x10004)
        return;
    if (creature->state == 0x29 && hit->type == 15) {
        creature_attack_target(creature, source);
        creature_play_alert_clip(creature, 100);
        return;
    }
    if (creature->health <= 0)
        return;

    joint = 0x447;
    if (hit->joint != 0)
        joint = hit->joint;
    if (!actor_joint_world_position((Actor *)creature, joint, &joint_pos))
        actor_send_message((Actor *)creature, source, 126, (int)&joint_pos, 0);

    p = position_of(source);
    scratch.x = p->x - joint_pos.x;
    scratch.y = p->y - joint_pos.y;
    scratch.z = p->z - joint_pos.z;
    hit_normalize(&scratch);
    dir = scratch;

    behaviour = creature->link->actor;

    /* The blame: the source when it is a player or NPC (kinds 5-7), else
     * the actor it is attached to, else its owner, else the source. */
    if ((unsigned int)(source->kind - 5) < 3) {
        blame = source;
    } else {
        blame = 0;
        if (source->attach)
            blame = ((Attach *)source->attach)->parent;
        if (blame == 0) {
            blame = source;
            if (source->owner)
                blame = source->owner;
        }
    }

    if (hit->type == 9) {
        if (creature->field_184 < 60)
            creature->field_1c8 = creature->field_1c8 - ((float)hit->damage * 0.033333335f) * 0.01f;
    } else if (hit->type == 10) {
        if ((source->type == 300 && creature->armor->armor >= 52)
            || (source->type == 301 && creature->armor->armor >= 76)) {
            scratch.x = -dir.x;
            scratch.y = -dir.y;
            scratch.z = -dir.z;
            impact_sparks(&joint_pos, 3, 8, 0, &dir, &scratch, 0, 2.0f, 4.905f);
            return;
        }
        f = FLOAT_FIELD(creature->field_1cc) + (float)hit->damage * 0.01f;
        FLOAT_FIELD(creature->field_1cc) = f;
        if (1.0f <= f) {
            actor_send_message((Actor *)creature, blame, 0x66, 0, 0);
            creature->field_1cc = 0;
        } else if (!(creature->state & 0x8000000)) {
            clip = creature_light_hit_clip(creature);
            if (clip != 0 && creature->anim->upper_playing == 0) {
                actor_start_clip((Actor *)creature, clip, 2);
                if ((unsigned int)(clip - 272) >= 29) {
                    if (creature->state != STATE_KNOCKED && creature->state != STATE_SIDE_HIT
                        && creature->state != STATE_HIT_FALL && creature->state != STATE_LIGHT_HIT)
                        creature->prev_state = creature->state;
                    creature->state = STATE_LIGHT_HIT;
                }
            }
        }
    } else if (hit->type == 12) {
        if ((int)behaviour->flags2 < 0)
            actor_send_message((Actor *)creature, blame, 0x66, 0, 0);
    } else if (hit->type == 11 || hit->type == 13) {
        actor_take_damage((Actor *)creature, source, hit->damage, hit->type);
    } else {
        taken = actor_take_damage((Actor *)creature, source, hit->damage, hit->type);
        if (creature->flags2 & 0x200)
            creature->field_248 = 0.5f;
        else if (creature->field_240 > 0 && creature->state != STATE_HIT_FALL)
            creature->field_240 = creature->field_240 - taken;
        if (taken == 0) {
            /* nothing taken: sparks 0.4 along the direction off the hit point */
            RwV3d spark, away;

            away.x = -dir.x;
            away.y = -dir.y;
            away.z = -dir.z;
            spark.x = joint_pos.x + dir.x * 0.4f;
            spark.y = joint_pos.y + dir.y * 0.4f;
            spark.z = joint_pos.z + dir.z * 0.4f;
            impact_sparks(&spark, 6, 8, 0, &dir, &away, 0, 2.0f, 4.905f);
        } else {
            creature->flags2 = creature->flags2 | 0x8000;
            if (hit->type == 1 && (unsigned int)taken < creature->field_180) {
                if ((creature->flags2 & 0x12) == 0x2) {
                    union { unsigned char b[4]; unsigned int w; } colour;
                    float t = creature->field_18 + creature->field_1c;
                    RwV3d burst;

                    colour.b[2] = 63;
                    colour.b[1] = 127;
                    colour.b[0] = 255;
                    if (t < 0.0f)
                        t = 0.0f;
                    else if (1.0f < t)
                        t = 1.0f;
                    colour.b[3] = 255;
                    colour.b[2] = (int)(t * (float)colour.b[2]);
                    colour.b[1] = (int)(t * (float)colour.b[1]);
                    colour.b[0] = (int)(t * (float)colour.b[0]);
                    impact_set_spray_colour(colour.w);
                    dir.x = dir.x * 2.5f;
                    dir.y = dir.y * 2.5f;
                    dir.z = dir.z * 2.5f;
                    burst.x = dir.x * 0.2f;
                    burst.y = dir.y * 0.2f;
                    burst.z = dir.z * 0.2f;
                    joint_pos.x = joint_pos.x + burst.x;
                    joint_pos.y = joint_pos.y + burst.y;
                    joint_pos.z = joint_pos.z + burst.z;
                    impact_spray(5.0f, &joint_pos, &dir, 10);
                    if (creature->health - hit->damage < hit->damage) {
                        dir.x = dir.x * -2.0f;
                        dir.y = dir.y * -2.0f;
                        dir.z = dir.z * -2.0f;
                        impact_spray(10.0f, &joint_pos, &dir, 10);
                    }
                } else if (effect_container != 0) {
                    effect_start((Actor *)creature, effect_container->blood_effect, 0.3f, 0, 1, joint);
                }
                health_ratio = (float)creature->health / (float)creature->armor->max_health;
                if (!creature_is_down(creature)) {
                    if (behaviour->flags2 & 0x100) {
                        if (FLOAT_FIELD(creature->field_250) <= 0.0f
                            && !(creature->state & 0x10000000) && !(creature->flags2 & 0x10000)
                            && health_ratio < 0.6f && 0.2f < health_ratio) {
                            f = (1.0f - health_ratio) * 0.5f;
                            if (rand_float_range(0.0f, 1.0f) <= f
                                && anim_clip_lookup(229, creature->anim->group) != 0) {
                                creature->flags2 = creature->flags2 | 0x20000000;
                                creature->state = STATE_FLEE;
                                creature->field_248 = 0.5f;
                                creature->target = blame;
                            }
                        }
                    }
                    if (behaviour->flags2 & 0x200) {
                        if (FLOAT_FIELD(creature->field_250) <= 0.0f
                            && !(creature->state & 0x10000000) && !(creature->flags2 & 0x10000)
                            && health_ratio < 0.75f && 0.2f < health_ratio
                            && creature->anim->clip != 88) {
                            f = 1.0f - health_ratio;
                            if (f < 0.0f || rand_float_range(0.0f, 1.0f) <= f)
                                creature_dodge(creature, blame);
                        }
                    }
                }
            }
        }
    }

    /* A knock (types 4, 7, 8) out of a state that can take one. */
    if ((hit->type == 4 || hit->type == 7 || hit->type == 8)
        && !(creature->state & 0x10000000)
        && creature->state != STATE_KNOCKED && creature->state != STATE_SIDE_HIT
        && creature->link->word_0c != 3) {
        float reach, distance;
        RwV3d hitter, body_point;

        hitter = *position_of(source);
        if (source->kind == 12) {
            reach = ACTOR_FIELD(source, float, 0x1a0);
            actor_joint_world_position(source, 2, &hitter);
        } else {
            reach = 3.0f;
            if (source->kind == 19)
                reach = ACTOR_FIELD(source, float, 0x198);
        }
        actor_body_point_at_height(&body_point, (Actor *)creature, &hitter);
        distance = vu0_distance(&hitter, &body_point);
        if (distance <= reach) {
            if (creature->flags & 0x60000) {
                f = 0.0f;
                actor_send_message(source, (Actor *)creature, 0x7a, (int)&f, 0);
                launch_away(creature, source, f);
            } else {
                short turn;
                int force;

                clip = 0;
                if (hit->type != 7)
                    clip = creature_side_hit_clip(creature, source);
                if (clip == 0) {
                    clip = creature_start_hit_clip(creature);
                    hit->type = 7;
                }
                if (clip != 0) {
                    actor_start_clip((Actor *)creature, clip, 18);
                    creature->prev_state = creature->state;
                    if (hit->type == 7) {
                        creature->state = STATE_STAGGER;
                        creature->anim->rate = 1.0f;
                    } else {
                        creature->field_244 = (float)creature->field_224;
                        creature->field_248 = (float)creature->field_228;
                        creature->state = STATE_KNOCKED;
                        creature->anim->rate = creature->armor->field_28;
                    }
                    f = 0.0f;
                    actor_send_message(source, (Actor *)creature, 0x7a, (int)&f, 0);
                    f = f * creature->armor->field_30 * ((distance * 0.5f) / reach + 0.5f);
                    if (0.25f < f)
                        f = 0.25f;
                    if (hit->type == 7)
                        f = f * 0.5f;
                    force = (int)(f * 256.0f);
                    turn = turn_from_hit(creature, source);
                    *(int *)&creature->partner = ((force & 0xffff) << 16) + turn;
                }
            }
        }
    }

    if (creature->state & 0x20000000) {
        if (creature->health > 0)
            return;
        creature->flags = creature->flags | 0x1000000;
        return;
    }

    if (creature->health <= 0) {
        AiRecord *ai;

        creature->health = 0;
        ai = creature_ai_record(creature->type, creature->anim->group);
        if (ai->word_0c == 3) {
            boss_health_bar_set(0);
            boss_health_bar_set_max(0);
        } else {
            if (creature->type == 0x29 || creature->type == 0x39 || creature->type == 0x38) {
                if (creature->gun_damage_scale > 0.0f)
                    creature_death_blast(creature);
                return;
            }
            if (creature->type == 0x2e && creature->weapon != 0) {
                actor_send_message(creature->weapon, (Actor *)creature, 1, 0, 0);
                return;
            }
            if (hit->type == 4) {
                if (creature->swap_model != 0) {
                    if (!actor_joint_world_position((Actor *)creature, 0x447, &scratch)) {
                        p = position_of((Actor *)creature);
                        scratch.x = p->x;
                        scratch.y = p->y;
                        scratch.z = p->z;
                        scratch.y = p->y + ((Actor *)creature)->height * 0.5f;
                    }
                    actor_play_sound(187, (Actor *)creature, 0, 0, 0.0f, 0.0f);
                    actor_change_model((Actor *)creature, creature->swap_model);
                    anim_set_clip(creature->anim, 223, 2);
                    creature->state = 0x1c000009;
                    creature->flags = creature->flags | 0x1000000;
                    if (creature->field_1ac != 0)
                        effect_start((Actor *)creature, creature->field_1ac, 0.0f, &scratch, 0, 0);
                    return;
                } else {
                    float near_range = 1.0f, far_range = 5.0f, scale, d;
                    int count = (hit->damage * 5) / creature->armor->max_health + 5;
                    RwV3d at;

                    if (count > 10)
                        count = 10;
                    p = position_of(source);
                    scratch = *p;
                    if (source->kind == 19) {
                        if (0.0f < ACTOR_FIELD(source, float, 0x194))
                            far_range = ACTOR_FIELD(source, float, 0x194);
                        if (0.0f < ACTOR_FIELD(source, float, 0x198))
                            near_range = ACTOR_FIELD(source, float, 0x198);
                    }
                    d = vu0_distance(&joint_pos, &scratch);
                    scale = far_range;
                    if (!(d < near_range) && far_range != near_range)
                        scale = near_range + (d - near_range) / (far_range - near_range);
                    if (creature->type != 31)
                        creature->field_234 = 1;
                    at = joint_pos;
                    actor_spawn_gib_burst(scale, (Actor *)creature, &at, count);
                    return;
                }
            }
            if (creature->flags2 & 2) {
                scratch = joint_pos;
                actor_spawn_gib_burst(3.0f, (Actor *)creature, &scratch, 10);
                return;
            }
            creature->flags2 = creature->flags2 & ~2u;
            creature->field_1c8 = 1.0f;
            creature->anim->rate = 1.0f;
            if (creature->flags & 0x60000) {
                scratch.x = ((Actor *)creature)->velocity.x * 0.5f;
                scratch.y = ((Actor *)creature)->velocity.y * 0.5f;
                scratch.z = ((Actor *)creature)->velocity.z * 0.5f;
                if (creature->state == (int)0xb8000001)
                    return;
                creature_jump_start(creature, &scratch);
                return;
            }
        }
        creature_enter_dead_state(creature);
        return;
    }

    /* Alive: the light reaction or knock-down, then the turn on the hitter. */
    if (creature->field_21c != 0 && !(creature->field_240 > 0)
        && !(creature->state & 0x10000000) && creature->link->word_0c != 3) {
        if (creature->flags & 0x40000) {
            launch_away(creature, source, 5.0f);
        } else if (creature->state == STATE_KNOCKED || creature->state == STATE_SIDE_HIT) {
            if (actor_clip_done((Actor *)creature)) {
                actor_start_clip((Actor *)creature, 0x47, 18);
                creature->field_248 = (float)creature->field_228;
            }
        } else {
            clip = creature_side_hit_clip(creature, source);
            actor_start_clip((Actor *)creature, clip, 18);
            creature->prev_state = creature->state;
            creature->state = STATE_KNOCKED;
            creature->field_244 = (float)creature->field_224;
            creature->field_248 = (float)creature->field_228;
            *(int *)&creature->partner = (int)turn_from_hit(creature, source);
        }
    } else if (creature->flags2 & 0x200) {
        if ((float)creature->health / (float)creature->armor->max_health < 0.1f)
            creature->state = 0xd;
    } else if (!(creature->state & 0x8000000) && hit->type != 0 && hit->type != 12
               && !(creature->flags2 & 4)) {
        rolled = rand_int_range(0, 100);
        clip = creature_light_hit_clip(creature);
        if (clip != 0 && creature->anim->upper_playing == 0
            && ((unsigned int)(rolled - 61) < 19 || creature->type == 0x21 || creature->type == 0x23)) {
            actor_start_clip((Actor *)creature, clip, 2);
            if ((unsigned int)(clip - 272) >= 29) {
                if (creature->state != STATE_KNOCKED && creature->state != STATE_SIDE_HIT
                    && creature->state != STATE_HIT_FALL && creature->state != STATE_LIGHT_HIT)
                    creature->prev_state = creature->state;
                creature->state = STATE_LIGHT_HIT;
            }
        }
    }

    if (creature->flags2 & 0x10000) {
        creature->target = 0;
        return;
    }
    if (creature->state & 0x10000000)
        return;
    if ((behaviour->flags2 & 0x1f) == 0 && creature->link->word_0c >= 0) {
        if ((int)behaviour->flags2 >= 0)
            return;
        creature_call_for_help(creature, blame);
        return;
    }
    {
        int st = creature->state;
        int not_busy = 0, wanted = 0, keep;

        if (st == STATE_FLEE || st == STATE_DODGE)
            return;
        if (st != STATE_ALERT)
            not_busy = st != 0x13;
        if (hit->type == 15)
            wanted = creature->type == 0x19;
        if ((unsigned int)(blame->kind - 5) < 2 && (not_busy || wanted) && creature->health > 0) {
            keep = (st & 0x8000000) != 0 || st == STATE_SIDE_HIT;
            creature_attack_target(creature, blame);
            if (keep) {
                creature->state = st;
                creature->prev_state = 0x13;
            } else {
                creature->route_node = 0;
                creature->ai_flags = creature->ai_flags | 1;
            }
            if (creature->flags & 0x8000)
                creature->flags = creature->flags | 0x4000;
            return;
        }
        if (st == STATE_ALERT || st == 0x13) {
            if (creature->target == 0)
                creature->state = 0xd;
            else if (creature->target->kind != 5)
                creature->target = blame;
        }
    }
}
