/* creature_on_hit 0x11f6a8: byte for byte the original's (match_check.py: MATCH, 2026-12-24, once compiled by the
 * game's own compiler, SN Systems' build, with its vectors padded to 16 bytes and the flag words read as
 * bit-fields).
 * A creature's reaction to a hit (message 10): the damage and its blood or sparks by hit type, the flee / dodge
 * rolls, the knock-down or light-hit clip, the death (boss bar, gibs, model swap, dead state) and last the turn on a
 * player or NPC that hit it. */
#define BUILT_AS_CXX
#include "creature.h"
#include "actor_kind.h"
#include "attach.h"
#include "fx.h"
#include "item.h"
#include "player.h"
#include "creature_update.h"
#include "actor.h"
#include "collision.h"
#include "rand.h"
#include "ammo.h"
#include "attach.h"
#include "maths.h"
#include "renderware.h"

/* A vector as the original keeps one: 16 bytes, the last word unused (inferred: the frame's slots, the actor's fields). */
typedef struct { RwV3d v; float unused; } __attribute__((aligned(16))) PaddedVec;

static __inline__ void copy_vec3(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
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

static __inline__ void add_vec3(RwV3d *dst, RwV3d *a, RwV3d *b)
{
    float x = a->x + b->x;
    float y = a->y + b->y;
    float z = a->z + b->z;

    dst->x = x;
    dst->y = y;
    dst->z = z;
}

static __inline__ void neg_vec3(RwV3d *dst, RwV3d *src)
{
    float x = -src->x;
    float y = -src->y;
    float z = -src->z;

    dst->x = x;
    dst->y = y;
    dst->z = z;
}

static __inline__ void scale_vec3(RwV3d *dst, RwV3d *v, float k)
{
    float x = v->x * k;
    float y = v->y * k;
    float z = v->z * k;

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

/* The distance from a to a point, which is copied first; both go to VU0 through one 28-byte block. */
static __inline__ float distance_to(RwV3d *a, RwV3d *point)
{
    RwV3d b __attribute__((aligned(16)));
    float buffer[7] __attribute__((aligned(16)));
    volatile float *p = buffer;
    float r;

    copy_vec3(&b, point);
    p[0] = a->x;
    p[1] = a->y;
    p[2] = a->z;
    p[4] = b.x;
    p[5] = b.y;
    p[6] = b.z;
    VU0_DISTANCE_T8_ASM(r, p, (p + 4));
    return r;
}

/* The kind of hit, as the type of its own the original gives it (inferred: the order of its loads). */
typedef enum { HIT_NONE = 0, HIT_KNOCK_OFF = 7, HIT_LAST = 15 } HitType;
/* The creature's own data block at actor +0x168, only the words this function reads (creature.h names them). */
typedef struct CreatureData {
    int template_model;          /* +0x00 (+0x168) Creature.template_model; not read here (verified layout) */
    int section;                 /* +0x04 the world section it is in */
    unsigned int life_flags;     /* +0x08 (+0x170) Creature.life_flags */
    int template_type;           /* +0x0c (+0x174) Creature.template_type */
    int spawner;                 /* +0x10 (+0x178) Creature.spawner */
    int start_health;            /* +0x14 (+0x17c) Creature.spawn_health */
    unsigned int full_health;    /* +0x18 */
    unsigned int full_armor;     /* +0x1c */
    float sight;                 /* +0x20 (+0x188) Creature.sight */
    int route_index;             /* +0x24 (+0x18c) Creature.route_index */
    int weapon_decl;             /* +0x28 (+0x190) Creature.weapon_decl */
    unsigned int near_range;     /* +0x2c (+0x194) Creature.near_range */
    unsigned int far_range;      /* +0x30 (+0x198) Creature.far_range */
    unsigned int spray_colour;   /* +0x34 */
    int shadow_type;             /* +0x38 (+0x1a0) Creature.shadow_type */
    float mass;                  /* +0x3c (+0x1a4) Creature.mass */
    int death_effect;            /* +0x40 (+0x1a8) Creature.death_effect */
    void *swap_effect;           /* +0x44 */
    int swap_model;              /* +0x48 */
    void *actions;               /* +0x4c (+0x1b4) Creature.actions */
    int actions_count;           /* +0x50 (+0x1b8) Creature.actions_count */
    int actions_cursor;          /* +0x54 (+0x1bc) Creature.actions_cursor */
    int actions_mask;            /* +0x58 (+0x1c0) Creature.actions_mask */
    AttackRecord *attack;        /* +0x5c (+0x1c4) Creature.attack */
    float field_60;              /* +0x60 (+0x1c8) Creature.field_1c8: drained by hit type 9, no reader found
                                  * (verified: no use found) */
    float stun_buildup;          /* +0x64 (+0x1cc) hit type 10's damage summed; at 1.0 message 0x66 (verified) */
    float move_range;            /* +0x68 (+0x1d0) Creature.move_range */
    int weapon_type;             /* +0x6c (+0x1d4) Creature.weapon_type */
    Actor *watched;              /* +0x70 (+0x1d8) Creature.watched */
    Actor *weapon;               /* +0x74 */
    Actor *listener;             /* +0x78 (+0x1e0) Creature.listener */
    Actor *held_item;            /* +0x7c (+0x1e4) Creature.held_item */
    float trigger_wait;          /* +0x80 (+0x1e8) Creature.trigger_wait */
    int hold_trigger;            /* +0x84 (+0x1ec) Creature.hold_trigger */
    int hold_flags;              /* +0x88 (+0x1f0) Creature.hold_flags */
    int route_mode;              /* +0x8c (+0x1f4) Creature.route_mode */
    HitType last_hit_type;       /* +0x90 */
    char unknown_94[0x08];       /* +0x94 not read here */
    int voice_handle;            /* +0x9c (+0x204) Creature.voice_handle */
    int enable_flag;             /* +0xa0 (+0x208) Creature.enable_flag */
    float gun_damage_scale;      /* +0xa4 */
    int voice_line_0;            /* +0xa8 (+0x210) Creature.voice_line_0 */
    int voice_line_1;            /* +0xac (+0x214) Creature.voice_line_1 */
    int voice_line_2;            /* +0xb0 (+0x218) Creature.voice_line_2 */
    int regen_percent;           /* +0xb4 */
    int regen_amount;            /* +0xb8 (+0x220) Creature.regen_amount; not read here (verified layout) */
    int knock_time_a;            /* +0xbc */
    int knock_time_b;            /* +0xc0 */
    int always_update;           /* +0xc4 (+0x22c) Creature.always_update */
    int formation_index;         /* +0xc8 (+0x230) Creature.formation_index */
    int gibbed;                  /* +0xcc (+0x234) set when a type-4 death gibs it (verified) */
    unsigned int ai_flags;       /* +0xd0 */
    void *knock;                 /* +0xd4 the push's size (8.8) in the top half, its heading in the bottom */
    int health;                  /* +0xd8 */
    float knock_a;               /* +0xdc */
    float knock_b;               /* +0xe0 */
    AiRecord *ai;                /* +0xe4 */
    float timer;                 /* +0xe8 */
} CreatureData;

/* A shot's data block, and a weapon's: the words this function reads. */
typedef struct ShotData {
    int unknown_00[11];          /* +0x00 words this function does not read; the view serves both a weapon's and a
                                  * shot's block (verified: no use found) */
    float blast_far;             /* +0x2c */
    float blast_near;            /* +0x30 */
    int unknown_34;              /* +0x34 not read here (a weapon's lock_range, a shot's w34) (verified: no use found) */
    float knock_reach;           /* +0x38 */
} ShotData;

/* The actor's two flag words read as single bits. */
typedef struct FlagBits {
    unsigned long unknown_0 : 33;   /* bits 0 to 32: the flags word and flags2 bit 0, not tested here (verified: no use
                                     * found) */
    unsigned long bleeds : 1;    /* flags2 0x02 */
    unsigned long unknown_34 : 2;   /* bits 34 and 35: flags2 0x04 and 0x08, not tested through this view (verified: no
                                     * use found) */
    unsigned long bloodless : 1; /* flags2 0x10 */
} FlagBits;
#define FLAG_BITS(a) ((FlagBits *)&(a)->flags)

#define HIT_TYPE(h) (*(HitType *)&(h)->type)

#define POSITION(a) ((a)->attach ? actor_target_position((a)->attach) : &(a)->pos)
#define SOFT_STATE(s) ((s) != CREATURE_STATE_KNOCKED && (s) != CREATURE_STATE_SIDE_HIT)

/* o = the way an actor faces: its forward row, or that of what it is attached to. */
static __inline__ void actor_forward(RwV3d *o, Actor *a)
{
    if (a->attach)
        copy_vec3(o, &((RwMatrix *)path_point_position(a->attach))->at);
    else
        copy_vec3(o, &a->forward);
}

/* The actor to blame for a hit: the one that struck, or who it is attached to or belongs to. */
static __inline__ Actor *hit_source(Actor *attacker)
{
    if (attacker->kind == KIND_PLAYER || attacker->kind == KIND_NPC || attacker->kind == KIND_CREATURE)
        return attacker;
    if (attacker->attach && ((Attach *)attacker->attach)->parent)
        return ((Attach *)attacker->attach)->parent;
    if (attacker->owner)
        return attacker->owner;
    return attacker;
}

/* Starts the light-hit clip, and its state when the clip is not a mere twitch. */
#define LIGHT_HIT(clip) \
    { \
        actor_start_clip(actor, clip, 2); \
        if (clip < 272 || clip > 300) { \
            if (c->state != CREATURE_STATE_KNOCKED && c->state != CREATURE_STATE_SIDE_HIT \
                && c->state != CREATURE_STATE_GET_UP && c->state != CREATURE_STATE_LIGHT_HIT) \
                c->prev_state = c->state; \
            c->state = CREATURE_STATE_LIGHT_HIT; \
        } \
    }

/* Throws the creature off the ground, away from the one that hit it. */
#define THROW_AWAY(push) \
    { \
        PaddedVec way; \
        PaddedVec place; \
        PaddedVec below; \
        float speed; \
 \
        actor_forward(&way.v, source); \
        copy_vec3(&place.v, POSITION(actor)); \
        copy_vec3(&below.v, &place.v); \
        speed = push / (jump_speed_for_distance(place.v.y, collision_floor_height_below(&below.v, 0, 10.0f), 0.0f) * 30.0f); \
        way.v.x = way.v.x * speed; \
        way.v.y = 0.0f * speed; \
        way.v.z = way.v.z * speed; \
        creature_jump_start(c, &way.v); \
    }

/* The heading (2048 to a half turn) that knocks the creature the way the other faces. */
#define KNOCK_HEADING(heading) \
    { \
        PaddedVec way; \
 \
        actor_forward(&way.v, source); \
        way.v.y = 0.0f; \
        vec3_normalize_inline(&way.v); \
        heading = (int)(atan2f(way.v.x, way.v.z) * 2048.0f / 6.2831855f) + 0x600; \
        { \
            PaddedVec a; \
            PaddedVec b; \
            PaddedVec a2; \
            PaddedVec b2; \
            PaddedVec a3; \
            PaddedVec b3; \
            float side; \
 \
            actor_forward(&a.v, actor); \
            actor_forward(&b.v, source); \
            side = a.v.x * b.v.x; \
            actor_forward(&a2.v, actor); \
            actor_forward(&b2.v, source); \
            side += a2.v.y * b2.v.y; \
            actor_forward(&a3.v, actor); \
            actor_forward(&b3.v, source); \
            if (side + a3.v.z * b3.v.z >= 0.0f) \
                heading = -heading; \
        } \
    }

static __inline__ int knock_word(unsigned short size, short heading)
{
    return (size << 16) + heading;
}

void creature_on_hit(Creature *c, Actor *source, CreatureHit *hit)
{
    Actor *actor = (Actor *)c;
    CreatureData *data = (CreatureData *)ACTOR_DATA(actor);
    PaddedVec place;             /* where the hit landed */
    PaddedVec way;               /* from there to the hitter */
    AiInfo *info;
    Actor *blame;                /* the actor the hit is blamed on */
    int joint;

    data->last_hit_type = HIT_TYPE(hit);
    if (data->section == -1 && data->full_armor > 1000)
        return;
    if ((c->flags2 & 0x10004) == 0x10004)
        return;
    if (c->state == CREATURE_STATE_LOOK_AROUND && HIT_TYPE(hit) == 15) {
        creature_attack_target(c, source);
        creature_play_alert_clip(c, 100);
        return;
    }
    if (c->health <= 0)
        return;
    joint = 1095;
    if (hit->joint)
        joint = hit->joint;
    if (!actor_joint_world_position(actor, joint, &place.v))
        actor_send_message(actor, source, MSG_AIM_POINT, (int)&place, 0);
    sub_vec3(&way.v, POSITION(source), &place.v);
    vec3_normalize_inline(&way.v);
    info = data->ai->info;
    blame = hit_source(source);
    if (HIT_TYPE(hit) == 9) {
        if (data->full_armor < 60)
            data->field_60 -= (float)hit->damage * 0.033333335f * 0.01f;
    } else if (HIT_TYPE(hit) == 10) {
        if ((source->type == 300 && c->armor->armor >= 52) || (source->type == 301 && c->armor->armor >= 76)) {
            PaddedVec away;

            neg_vec3(&away.v, &way.v);
            impact_sparks(&place.v, 3, 2.0f, 8, 4.905f, 0, &way.v, &away.v, 0);
            return;
        }
        data->stun_buildup += (float)hit->damage * 0.01f;
        if (data->stun_buildup >= 1.0f) {
            actor_send_message(actor, blame, 0x66, 0, 0);
            data->stun_buildup = 0.0f;
        } else if (!(c->state & CREATURE_STATE_COMBAT) && HIT_TYPE(hit) && HIT_TYPE(hit) != 12) {
            int clip = creature_light_hit_clip(c);

            if (clip && !c->anim->upper_playing)
                LIGHT_HIT(clip)
        }
    } else if (HIT_TYPE(hit) == 12) {
        if ((int)info->flags < 0)
            actor_send_message(actor, blame, 0x66, 0, 0);
    } else if (HIT_TYPE(hit) == 11 || HIT_TYPE(hit) == 13) {
        actor_take_damage(actor, source, hit->damage, HIT_TYPE(hit), 0);
    } else {
        int taken = actor_take_damage(actor, source, hit->damage, HIT_TYPE(hit), 0);

        if (c->flags2 & 0x200)
            data->knock_b = 0.5f;
        else if (data->health > 0 && c->state != CREATURE_STATE_GET_UP)
            data->health -= taken;
        if (taken) {
            c->flags2 |= 0x8000;
            if (HIT_TYPE(hit) == 1 && (unsigned int)taken < data->full_health) {
                RwRGBA colour __attribute__((aligned(16)));
                float ratio;

                if (FLAG_BITS(c)->bleeds && !FLAG_BITS(c)->bloodless) {
                    float tone = c->tone_a + c->tone_b;

                    colour.blue = 63;
                    colour.green = 127;
                    colour.red = 255;
                    if (tone < 0.0f)
                        tone = 0.0f;
                    else if (tone > 1.0f)
                        tone = 1.0f;
                    colour.blue = (int)(tone * (float)colour.blue);
                    colour.green = (int)(tone * (float)colour.green);
                    colour.red = (int)(tone * (float)colour.red);
                    colour.alpha = 255;
                    ((void (*)(RwRGBA))impact_set_spray_colour)(colour);
                    scale_vec3(&way.v, &way.v, 2.5f);
                    {
                        PaddedVec step;

                        scale_vec3(&step.v, &way.v, 0.2f);
                        add_vec3(&place.v, &place.v, &step.v);
                    }
                    impact_spray(5.0f, &place.v, &way.v, 10);
                    if (c->health - hit->damage < hit->damage) {
                        scale_vec3(&way.v, &way.v, -2.0f);
                        impact_spray(10.0f, &place.v, &way.v, 10);
                    }
                } else if (effect_container) {
                    effect_start(actor, effect_container->blood_effect, 0, 1, 0.3f, joint);
                    colour.blue = data->spray_colour & 0xff;
                    colour.green = (data->spray_colour & 0xff00) >> 8;
                    colour.red = (data->spray_colour & 0xff0000) >> 16;
                }
                ratio = (float)c->health / (float)c->armor->max_health;
                if (!creature_is_down(c)) {
                    if ((info->flags & 0x100) && data->timer <= 0.0f && !(c->state & CREATURE_STATE_UNINTERRUPTIBLE)
                        && !(c->flags2 & 0x10000) && ratio < 0.6f && ratio > 0.2f) {
                        float chance = (1.0f - ratio) * 0.5f;

                        if (rand_float_range(0.0f, 1.0f) <= chance && anim_clip_lookup(229, c->anim->group)) {
                            c->flags2 |= 0x20000000;
                            c->state = CREATURE_STATE_FLEE;
                            data->knock_b = 0.5f;
                            c->target = blame;
                        }
                    }
                    if ((info->flags & 0x200) && data->timer <= 0.0f && !(c->state & CREATURE_STATE_UNINTERRUPTIBLE)
                        && !(c->flags2 & 0x10000) && ratio < 0.75f && ratio > 0.2f) {
                        float chance = 1.0f - ratio;

                        if (c->anim->clip != 88 && (chance < 0.0f || rand_float_range(0.0f, 1.0f) <= chance))
                            creature_dodge(c, blame);
                    }
                }
            }
        } else {
            PaddedVec away;
            PaddedVec spot;
            PaddedVec step;

            neg_vec3(&away.v, &way.v);
            scale_vec3(&step.v, &way.v, 0.4f);
            add_vec3(&spot.v, &place.v, &step.v);
            impact_sparks(&spot.v, 6, 2.0f, 8, 4.905f, 0, &way.v, &away.v, 0);
            taken = 1;   /* nudge: the original sets something here that nothing reads (verified: three registers
                          * differ without it); that it is this variable is inferred */
        }
    }

    if ((HIT_TYPE(hit) == 4 || HIT_TYPE(hit) == 7 || HIT_TYPE(hit) == 8) && !(c->state & CREATURE_STATE_UNINTERRUPTIBLE)
        && c->state != CREATURE_STATE_KNOCKED && c->state != CREATURE_STATE_SIDE_HIT && data->ai->mode != 3) {
        PaddedVec hitter;
        PaddedVec body;
        float reach;
        float distance;

        copy_vec3(&hitter.v, POSITION(source));
        if (source->kind == KIND_WEAPON) {
            reach = ((ShotData *)ACTOR_DATA(source))->knock_reach;
            actor_joint_world_position(source, 2, &hitter.v);
        } else {
            reach = source->kind == KIND_AMMO ? ((ShotData *)ACTOR_DATA(source))->blast_near : 3.0f;
        }
        actor_body_point_at_height(&body.v, actor, &hitter.v);
        {
            PaddedVec from;

            copy_vec3(&from.v, &hitter.v);
            distance = distance_to(&from.v, &body.v);
        }
        if (distance <= reach) {
            if (c->flags & 0x60000) {
                float push = 0.0f;

                actor_send_message(source, actor, MSG_KNOCKBACK, (int)&push, 0);
                THROW_AWAY(push)
            } else {
                int clip = 0;

                if (HIT_TYPE(hit) != 7)
                    clip = creature_side_hit_clip(c, source);
                if (!clip) {
                    clip = creature_start_hit_clip(c);
                    HIT_TYPE(hit) = HIT_KNOCK_OFF;
                }
                if (clip) {
                    float push;
                    unsigned short size;
                    short heading;

                    actor_start_clip(actor, clip, 18);
                    c->prev_state = c->state;
                    if (HIT_TYPE(hit) != 7) {
                        data->knock_a = (float)data->knock_time_a;
                        data->knock_b = (float)data->knock_time_b;
                        c->anim->rate = c->armor->reaction_rate;
                        c->state = CREATURE_STATE_KNOCKED;
                    } else {
                        c->anim->rate = 1.0f;
                        c->state = CREATURE_STATE_STAGGER;
                    }
                    push = 0.0f;
                    actor_send_message(source, actor, MSG_KNOCKBACK, (int)&push, 0);
                    push = push * c->armor->knockback_scale * (distance * 0.5f / reach + 0.5f);
                    if (push > 0.25f)
                        push = 0.25f;
                    if (HIT_TYPE(hit) == 7)
                        push = push * 0.5f;
                    size = (int)(push * 256.0f);
                    KNOCK_HEADING(heading)
                    data->knock = (void *)knock_word(size, heading);
                }
            }
        }
    }
    if (c->state & CREATURE_STATE_OWN_UPDATE) {
        if (c->health <= 0)
            c->flags |= 0x1000000;
        return;
    }
    if (c->health <= 0) {
        c->health = 0;
        if (creature_ai_record(c->type, c->anim->group)->mode == 3) {
            boss_health_bar_set(0);
            boss_health_bar_set_max(0);
            creature_enter_dead_state(c);
        } else {
            if (c->type == 0x29 || c->type == 0x39 || c->type == 0x38) {
                if (data->gun_damage_scale > 0.0f)
                    creature_death_blast(c);
                return;
            }
            if (c->type == 0x2e && data->weapon) {
                actor_send_message(data->weapon, actor, MSG_START, 0, 0);
                return;
            }
            if (HIT_TYPE(hit) == 4) {
                if (data->swap_model) {
                    PaddedVec spot;

                    if (!actor_joint_world_position(actor, 1095, &spot.v)) {
                        copy_vec3(&spot.v, POSITION(actor));
                        spot.v.y += actor->height * 0.5f;
                    }
                    actor_play_sound(187, actor, 0, 0.0f, 0.0f, 0);
                    actor_change_model(actor, data->swap_model);
                    anim_set_clip(c->anim, 223, 2);
                    c->flags |= 0x1000000;
                    c->state = CREATURE_STATE_DEATH_CLIP;
                    if (data->swap_effect)
                        effect_start(actor, (int)data->swap_effect, &spot.v, 0, 0.0f, 0);
                } else {
                    PaddedVec from;
                    float far_range = 5.0f;
                    float near_range = 1.0f;
                    float scale;
                    float distance;
                    int count = hit->damage * 5 / c->armor->max_health + 5;

                    if (count > 10)
                        count = 10;
                    copy_vec3(&from.v, POSITION(source));
                    if (source->kind == KIND_AMMO) {
                        ShotData *shot = (ShotData *)ACTOR_DATA(source);

                        if (shot->blast_far > 0.0f)
                            far_range = shot->blast_far;
                        if (shot->blast_near > 0.0f)
                            near_range = shot->blast_near;
                    }
                    distance = point_distance(&place.v, &from.v);
                    if (distance < near_range)
                        scale = far_range;
                    else if (far_range == near_range)
                        scale = far_range;
                    else
                        scale = near_range + (distance - near_range) / (far_range - near_range);
                    if (c->type != 0x1f)
                        data->gibbed = 1;
                    {
                        PaddedVec at;

                        copy_vec3(&at.v, &place.v);
                        actor_spawn_gib_burst(scale, actor, &at.v, count);
                    }
                }
                return;
            }
            if (c->flags2 & 2) {
                PaddedVec at;

                copy_vec3(&at.v, &place.v);
                actor_spawn_gib_burst(3.0f, actor, &at.v, 10);
                return;
            }
            c->flags2 &= 0xfffffffd;
            data->field_60 = 1.0f;
            c->anim->rate = 1.0f;
            if (!(c->flags & 0x60000)) {
                creature_enter_dead_state(c);
            } else {
                PaddedVec velocity;

                copy_vec3(&velocity.v, &actor->velocity);
                scale_vec3(&velocity.v, &velocity.v, 0.5f);
                if (c->state != CREATURE_STATE_JUMP)
                    creature_jump_start(c, &velocity.v);
            }
        }
        return;
    }

    if (data->regen_percent && data->health <= 0 && !(c->state & CREATURE_STATE_UNINTERRUPTIBLE) && data->ai->mode != 3) {
        if (c->flags & 0x40000) {
            float push = 5.0f;

            THROW_AWAY(push)
        } else if (c->state != CREATURE_STATE_KNOCKED && c->state != CREATURE_STATE_SIDE_HIT) {
            short heading;
            unsigned short size = 0;
            int clip = creature_side_hit_clip(c, source);

            actor_start_clip(actor, clip, 18);
            c->prev_state = c->state;
            c->state = CREATURE_STATE_KNOCKED;
            data->knock_a = (float)data->knock_time_a;
            data->knock_b = (float)data->knock_time_b;
            KNOCK_HEADING(heading)
            data->knock = (void *)((size << 16) + heading);
        } else if (actor_clip_done(actor)) {
            actor_start_clip(actor, 0x47, 18);
            data->knock_b = (float)data->knock_time_b;
        }
    } else if (c->flags2 & 0x200) {
        if ((float)c->health / (float)c->armor->max_health < 0.1f)
            c->state = CREATURE_STATE_IDLE;
    } else if (!(c->state & CREATURE_STATE_COMBAT) && HIT_TYPE(hit) && HIT_TYPE(hit) != 12 && !(c->flags2 & 4)) {
        int roll = rand_int_range(0, 100);
        int clip = creature_light_hit_clip(c);

        if (clip && !c->anim->upper_playing && ((roll > 60 && roll < 80) || c->type == 0x21 || c->type == 0x23))
            LIGHT_HIT(clip)
    }
    if (c->flags2 & 0x10000) {
        c->target = 0;
        return;
    }
    if (c->state & CREATURE_STATE_UNINTERRUPTIBLE)
        return;
    if (!(info->flags & 0x1f) && data->ai->mode >= 0) {
        if ((int)info->flags < 0)
            creature_call_for_help(c, blame);
        return;
    }
    {
        int state = c->state;
        int free;
        int wanted;
        int person;

        if (c->state == CREATURE_STATE_FLEE || c->state == CREATURE_STATE_DODGE)
            return;
        person = blame->kind == KIND_PLAYER || blame->kind == KIND_NPC;
        free = c->state != CREATURE_STATE_FLEE && c->state != CREATURE_STATE_MELEE && c->state != CREATURE_STATE_ATTACK;
        wanted = HIT_TYPE(hit) == 15 && c->type == 0x19;
        if (person && (free || wanted) && c->health > 0) {
            int keep = 0;

            if ((c->state & CREATURE_STATE_COMBAT) || c->state == CREATURE_STATE_SIDE_HIT)
                keep = 1;
            creature_attack_target(c, blame);
            if (keep) {
                c->state = state;
                c->prev_state = CREATURE_STATE_ATTACK;
            } else {
                c->route_node = 0;
                data->ai_flags |= 1;
            }
            if (c->flags & 0x8000)
                c->flags |= 0x4000;
        } else if (c->state == CREATURE_STATE_MELEE || c->state == CREATURE_STATE_ATTACK) {
            if (!c->target)
                c->state = CREATURE_STATE_IDLE;
            else if (c->target->kind != KIND_PLAYER)
                c->target = blame;
        }
    }
}
