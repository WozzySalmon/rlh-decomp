/* boss57_melee_phase 0x108558: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since its vectors
 * sit in blocks of their own, case by case, __builtin_fabsf, and actor_close_in_on_target's mode before its reach,
 * and it is built as C++).
 * Boss 0x57's melee phase, a state machine on Creature.boss_phase (verified: jump table at 0x3f5750, phases 1 to 15;
 * 4 and others do nothing). The player "being down" is message 0x71.   1  turns to a point level with itself, then
 * plays clip 146 (a leap up)      with the root scale set from the clip's travel, gravity and      collision off,
 * phase 2.   2  on the clip's event frame shakes the ground (boss57_slam_shake);      while the clip runs lifts
 * itself to the player's height; when done      restores scale, collision and gravity, clears the attack count and
 * goes to 6 if the player is down, else 3.   3  charges (boss57_charge); once close, clip 291 and phase 5.   5  the
 * run attack; when the upper clip is done, phase 8 (after an      attack or with the player down) or clip 113 and
 * phase 13.   6  closes in on the player at twice its scale (mode 1, then 0), then      clip 94 and phase 7; back to
 * 3 once the player is up.   7  on clip frames 14 and 54 hits the player (message 10, damage gun      damage scale x
 * 60 + 0.5, type 2) when he is within twice its scale      and in a 45 degree cone ahead on the ground plane; when
 * the clip is      done, phase 8.   8  picks a far point from the player, works out the leap's speed, 9.   9  runs
 * to the point's x, z; on arrival turns, clip 148 (a leap), 10;      on the way, while flags2 bit 0x100000 is set,
 * it also slides back along      its right axis 0.05 a step.   10 when the clip is done, clip 229 and phase 14.   14
 * once boss57_state_flag is clear: idle, target the player, wait 0.5      to 0.75 s, phase 11.   11 faces the
 * player, counts the wait down, then clip 93, phase 12.   12 as the gun phase's: fires the weapon on frame 48; when
 * the clip is      done the volley count rises: under 3 back to 11 with a new wait,      else phase 1.   13, 15 wait
 * for the clip (15 plays clip 100 first), then phase 3. */
#define BUILT_AS_CXX
#include "creature_update.h"
#include "path.h"
#include "rand.h"
#include "weapon.h"
#include "body.h"
#include "player.h"

/* the original reaches these gp-relative: this file's own data (OWN; scripts/own_fix.py, 2026-11-21) */
OWN(0x40f574, int boss57_melee_attacks);
OWN(0x40f578, int boss57_melee_volleys);
OWN(0x40f57c, float boss57_melee_leap_ratio);
OWN(0x40f580, float boss57_melee_timer);
OWN(0x40f584, int boss57_melee_started);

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

/* The boss's own data block at actor +0x168, only the words this function reads. */
typedef struct BossData {
    int template_model;          /* +0x00 (+0x168) Creature.template_model */
    int section;                 /* +0x04 (+0x16c) Creature.section */
    unsigned int life_flags;     /* +0x08 (+0x170) Creature.life_flags */
    int template_type;           /* +0x0c (+0x174) Creature.template_type */
    int spawner;                 /* +0x10 (+0x178) Creature.spawner */
    int start_health;            /* +0x14 (+0x17c) Creature.spawn_health */
    unsigned int max_health;     /* +0x18 (+0x180) Creature.max_health */
    int armor_value;             /* +0x1c (+0x184) Creature.armor_value */
    float sight;                 /* +0x20 (+0x188) Creature.view_angle */
    int route_index;             /* +0x24 (+0x18c) Creature.route_index */
    int weapon_decl;             /* +0x28 (+0x190) Creature.weapon_decl */
    unsigned int near_range;     /* +0x2c (+0x194) Creature.near_range */
    unsigned int far_range;      /* +0x30 (+0x198) Creature.far_range */
    unsigned int spray_colour;   /* +0x34 (+0x19c) Creature.spray_colour */
    int shadow_type;             /* +0x38 (+0x1a0) Creature.shadow_type */
    float mass;                  /* +0x3c (+0x1a4) Creature.mass */
    int death_effect;            /* +0x40 (+0x1a8) Creature.death_effect */
    int burst_effect;            /* +0x44 (+0x1ac) Creature.burst_effect */
    int swap_model;              /* +0x48 (+0x1b0) Creature.swap_model */
    void *actions;               /* +0x4c (+0x1b4) Creature.actions */
    int actions_count;           /* +0x50 (+0x1b8) Creature.actions_count */
    int actions_cursor;          /* +0x54 (+0x1bc) Creature.actions_cursor */
    int actions_mask;            /* +0x58 (+0x1c0) Creature.actions_mask */
    AttackRecord *attack;        /* +0x5c (+0x1c4) Creature.attack */
    char unknown_60[0x04];       /* +0x60 not read here */
    float stun_buildup;          /* +0x64 (+0x1cc) Creature.stun_buildup */
    float move_range;            /* +0x68 (+0x1d0) Creature.move_range */
    int weapon_type;             /* +0x6c (+0x1d4) Creature.weapon_type */
    Actor *watched;              /* +0x70 (+0x1d8) Creature.watched */
    Actor *weapon;               /* +0x74 (+0x1dc) Creature.weapon */
    Actor *listener;             /* +0x78 (+0x1e0) Creature.listener */
    Actor *held_item;            /* +0x7c (+0x1e4) Creature.held_item */
    float trigger_wait;          /* +0x80 (+0x1e8) Creature.trigger_wait */
    int hold_trigger;            /* +0x84 (+0x1ec) Creature.hold_trigger */
    int hold_flags;              /* +0x88 (+0x1f0) Creature.hold_flags */
    int route_mode;              /* +0x8c (+0x1f4) Creature.route_mode */
    int last_hit_type;           /* +0x90 (+0x1f8) Creature.last_hit_type */
    char unknown_94[0x08];       /* +0x94 not read here */
    int voice_handle;            /* +0x9c (+0x204) Creature.voice_handle */
    int enable_flag;             /* +0xa0 (+0x208) Creature.enable_flag */
    float gun_damage_scale;      /* +0xa4 */
    int voice_line_0;            /* +0xa8 (+0x210) Creature.voice_line_0 */
    int voice_line_1;            /* +0xac (+0x214) Creature.voice_line_1 */
    int voice_line_2;            /* +0xb0 (+0x218) Creature.voice_line_2 */
    int regen_percent;           /* +0xb4 (+0x21c) Creature.regen_percent */
    int regen_amount;            /* +0xb8 (+0x220) Creature.regen_amount */
    int down_duration;           /* +0xbc (+0x224) Creature.down_duration */
    int down_hit_duration;       /* +0xc0 (+0x228) Creature.down_hit_duration */
    int always_update;           /* +0xc4 (+0x22c) Creature.always_update */
    int formation_index;         /* +0xc8 (+0x230) Creature.formation_index */
    int gibbed;                  /* +0xcc (+0x234) Creature.gibbed */
    unsigned int ai_flags;       /* +0xd0 (+0x238) Creature.ai_flags */
    int partner;                 /* +0xd4 (+0x23c) Creature.state_data */
    int knockdown_health;        /* +0xd8 (+0x240) Creature.knockdown_health */
    float down_timer;            /* +0xdc (+0x244) Creature.down_timer */
    float state_timer;           /* +0xe0 (+0x248) Creature.state_timer */
    AiRecord *ai;                /* +0xe4 (+0x24c) Creature.ai */
    float cooldown;              /* +0xe8 (+0x250) Creature.cooldown */
    Actor *ambush_target;        /* +0xec (+0x254) Creature.ambush_target */
    int phase;                   /* +0xf0 */
} BossData;

#define POSITION(a) ((a)->attach ? actor_target_position((a)->attach) : &(a)->pos)

/* o = the way an actor faces: its forward row, or that of what it is attached to. */
static __inline__ void actor_forward(RwV3d *o, Actor *a)
{
    if (a->attach)
        copy_vec3(o, &((RwMatrix *)path_point_position(a->attach))->at);
    else
        copy_vec3(o, &a->forward);
}

/* o = the direction to the actor's left: its right row (or that of what it is attached to) turned round. */
static __inline__ void actor_left(RwV3d *o, Actor *a)
{
    if (a->attach)
        neg_vec3(o, (RwV3d *)path_point_position(a->attach));
    else
        neg_vec3(o, &a->right);
}

static __inline__ float dot_vec3(RwV3d *a, RwV3d *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

/* A vector divided by a length. */
static __inline__ void divide_vec3(RwV3d *v, float k)
{
    v->x = v->x / k;
    v->y = v->y / k;
    v->z = v->z / k;
}

void boss57_melee_phase(Creature *creature)
{
    Actor *self = (Actor *)creature;
    BossData *data = (BossData *)ACTOR_DATA(creature);
    PaddedVec own;
    PaddedVec player;

    copy_vec3(&own.v, POSITION(self));
    copy_vec3(&player.v, POSITION(controlled_actor));
    if (!boss57_melee_started)
        boss57_melee_started = 1;

    switch (data->phase) {
    case 15:
        if (creature->anim->clip != 100)
            actor_start_clip(self, 100, 18);
        else if (actor_clip_done(self))
            data->phase = 3;
        break;
    case 1: {
        PaddedVec point;

        copy_vec3(&point.v, POSITION(self));
        if (point.v.z < 198.0f)
            point.v.z += 1.0f;
        else
            point.v.z -= 1.0f;
        if (actor_turn_toward_point(self, &point.v, 0)) {
            PaddedVec apart;

            sub_vec3(&apart.v, &player.v, &own.v);
            actor_start_clip(self, 146, 2);
            data->phase = 2;
            creature->anim->root_scale = __builtin_fabsf(apart.v.y / boss57_clip146_offset.z);
            actor_disable_gravity(self);
            body_disable_collision(self);
        }
        break;
    }
    case 2:
        if (actor_clip_on_event_frame(self)) {
            boss57_slam_shake(self, &own.v, &player.v, 3.0f, 3.0f, 0.05f, 20.0f);
        } else if (!actor_clip_done(self)) {
            if (own.v.y < player.v.y) {
                own.v.y = player.v.y;
                copy_vec3(&self->last_pos, &own.v);
                actor_set_body_position(self, &own.v);
                creature->flags2 |= 0x40000;
            }
        } else {
            int down;   /* message 0x71 fills it */

            creature->anim->root_scale = 1.0f;
            creature->flags2 &= 0xfffffffb;
            body_enable_collision(self);
            actor_enable_gravity(self);
            actor_send_message(controlled_actor, self, MSG_IS_DOWN, (int)&down, 0);
            if (down)
                data->phase = 6;
            else
                data->phase = 3;
            boss57_melee_attacks = 0;
        }
        break;
    case 3:
        if (boss57_charge(creature)) {
            data->phase = 5;
            actor_start_clip(self, 291, 2);
            boss57_melee_attacks++;
        }
        break;
    case 5:
        boss57_run_attack(creature);
        if (actor_upper_done(self)) {
            int down;

            actor_send_message(controlled_actor, self, MSG_IS_DOWN, (int)&down, 0);
            if (boss57_melee_attacks > 0 || down) {
                data->phase = 8;
            } else {
                actor_start_clip(self, 113, 18);
                data->phase = 13;
            }
        }
        break;
    case 13:
        if (actor_clip_done(self))
            data->phase = 3;
        break;
    case 6: {
        float reach = creature->model_scale * 2.0f;
        int down;

        actor_send_message(controlled_actor, self, MSG_IS_DOWN, (int)&down, 0);
        if (!down)
            data->phase = 3;
        if (actor_close_in_on_target(self, controlled_actor, reach, 1, 0.0f)
            && actor_close_in_on_target(self, controlled_actor, reach, 0, 0.0f)) {
            data->phase = 7;
            actor_start_clip(self, 94, 18);
        }
        break;
    }
    case 7: {
        int frame = actor_clip_frame(self);

        if (frame == 14 || frame == 54) {
            PaddedVec from;
            PaddedVec to;
            PaddedVec way;
            PaddedVec ahead;
            float length;
            float reach;
            float facing;
            int near;

            copy_vec3(&from.v, POSITION(self));
            copy_vec3(&to.v, POSITION(controlled_actor));
            sub_vec3(&way.v, &to.v, &from.v);
            actor_forward(&ahead.v, self);
            way.v.y = 0.0f;
            reach = creature->model_scale * 2.0f;
            length = vec3_length_inline(&way.v);
            divide_vec3(&way.v, length);
            facing = dot_vec3(&ahead.v, &way.v);
            near = length < reach && facing > 0.707f;
            if (near) {
                CreatureHit hit;

                hit.damage = (int)(data->gun_damage_scale * 60.0f + 0.5f);
                hit.type = 2;
                hit.joint = 0;
                actor_send_message(controlled_actor, self, MSG_HIT, (int)&hit, 0);
            }
        }
        if (actor_clip_done(self))
            data->phase = 8;
        break;
    }
    case 8: {
        PaddedVec point;

        boss_far_point_from_target(&point.v, controlled_actor);
        boss57_melee_leap_ratio = __builtin_fabsf(boss57_clip148_offset.y) * ((point.v.y - player.v.y) / boss57_clip148_offset.z);
        copy_vec3(&boss57_melee_goal, &point.v);
        data->phase = 9;
        break;
    }
    case 9: {
        PaddedVec point;
        PaddedVec place;

        copy_vec3(&point.v, &boss57_melee_goal);
        copy_vec3(&place.v, POSITION(self));     /* never read: the original's own */
        point.v.y = own.v.y;
        if (path_step_run(self, (PathNode *)&point.v, boss57_melee_leap_ratio)) {
            if (actor_turn_toward_point(self, &point.v, 0)) {
                creature->anim->root_scale = (boss57_melee_goal.y - own.v.y) / boss57_clip148_offset.z;
                data->phase = 10;
                actor_start_clip(self, 148, 18);
                actor_disable_gravity(self);
                body_disable_collision(self);
                creature->flags2 |= 4;
            }
        } else if (creature->flags2 & 0x100000) {
            PaddedVec at;
            PaddedVec step;
            PaddedVec left;

            copy_vec3(&at.v, POSITION(self));
            actor_left(&left.v, self);
            scale_vec3(&step.v, &left.v, 0.05f);
            add_vec3(&at.v, &at.v, &step.v);
            actor_set_body_position(self, &at.v);
        }
        break;
    }
    case 10:
        if (actor_clip_done(self)) {
            actor_start_clip(self, 229, 17);
            data->phase = 14;
            boss57_state_flag = 1;
        }
        break;
    case 14:
        if (!boss57_state_flag) {
            actor_start_idle(self);
            creature->anim->root_scale = 1.0f;
            data->phase = 11;
            creature->target = controlled_actor;
            boss57_melee_volleys = 0;
            boss57_melee_timer = rand_float_range(0.5f, 0.75f);
        }
        break;
    case 11: {
        PaddedVec level;   /* never read: the original's own */
        int down;

        level.v.x = player.v.x;
        level.v.z = player.v.z;
        level.v.y = own.v.y;
        if (actor_turn_toward_point(self, &player.v, 0))
            actor_start_idle(self);
        boss57_melee_timer -= 0.033333335f;
        actor_send_message(controlled_actor, self, MSG_IS_DOWN, (int)&down, 0);
        if (boss57_melee_timer <= 0.0f && !down) {
            actor_start_clip(self, 93, 18);
            data->phase = 12;
        }
        break;
    }
    case 12:
        if (actor_clip_frame(self) == 48) {
            PaddedVec muzzle;
            PaddedVec aim;

            boss57_muzzle_position(creature, 0, &muzzle.v);
            sub_vec3(&aim.v, &player.v, &muzzle.v);
            weapon_hitscan((Weapon *)boss57_weapon, &muzzle.v, &aim.v, controlled_actor, 0);
        } else {
            actor_turn_at_rate(self, &player.v, 0, creature->armor->turn_rate);
        }
        if (actor_clip_done(self)) {
            actor_start_clip(self, 1, 17);
            if (++boss57_melee_volleys < 3) {
                boss57_melee_timer = rand_float_range(0.5f, 0.75f);
                data->phase = 11;
            } else {
                data->phase = 1;
            }
        }
        break;
    }
}
