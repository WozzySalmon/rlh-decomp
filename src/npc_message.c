/* npc_message 0x132c78: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since its vectors sit in
 * blocks of their own and its messages' words have types of their own, as creature_message's, and it is built as
 * C++).
 * A character's message handler. Messages 6 (give it an item to hold), 9, 10 (a hit: damage, sparks, knock-down,
 * death, gibs, the turn on the attacker), 0x12 (delete), 0x18, 0x1c-0x1e (clips), 0x29, 0x2a, 0x2b (route to a
 * node), 0x2c, 0x2e / 0x2f (set position / matrix), 0x32-0x3f (script and state commands, queries), 0x41-0x50, 0x5a
 * / 0x5b / 0x65 (step aside), 0x6b, 0x6e, 0x71, 0x73, 0x74, 0x76, 0x7a, 0x80-0x89 and 0x94. Returns 1 when handled,
 * 0 for any other message. Which messages mean what is from the code; the names are the port's where it has them.
 * The jump table is at 0x3f6260 (message - 6). */
#define BUILT_AS_CXX
#include "npc.h"
#include "actor_kind.h"
#include "attach.h"
#include "item.h"
#include "sound.h"
#include "cutscene.h"
#include "anim_frames.h"
#include "fx.h"
#include "system.h"
#include "actor.h"
#include "rand.h"
#include "creature.h"
#include "maths.h"
#include "renderware.h"
#include "path.h"


/* A vector as the original keeps one: 16 bytes, the last word unused (inferred: the frame's slots, the actor's fields). */
typedef struct { RwV3d v; float unused; } __attribute__((aligned(16))) PaddedVec;

static __inline__ void copy_vec3(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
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

static __inline__ void times_vec3(RwV3d *dst, RwV3d *v, float k)
{
    float x = k * v->x;
    float y = k * v->y;
    float z = k * v->z;

    dst->x = x;
    dst->y = y;
    dst->z = z;
}

/* A message word that is not an int: some type of its own (inferred: only so do its loads and stores keep the
 * original's order; creature_message has the same). */
typedef enum { WORD_NONE = 0, WORD_LAST = 0x7fffffff } Word;

/* The character's own data block at actor +0x168, only the words this function reads (npc.h names them). */
typedef struct NpcData {
    int model;                   /* +0x00 the model group (verified: npc_init) */
    int world_section;           /* +0x04 the world section (verified: actor_create) */
    unsigned int draw_flags;     /* +0x08 KIND_DATA_ bits (verified: actor_draw) */
    int kind;                    /* +0x0c */
    Actor *spawner;              /* +0x10 the spawn that made it (verified: spawn_copy) */
    int spawn_health;            /* +0x14 hit points at spawn (verified: npc_init_stats) */
    unsigned int full_health;    /* +0x18 */
    int full_armor;              /* +0x1c */
    float sight;                 /* +0x20 Npc.view_angle: the view cone in degrees (verified: npc_init_stats) */
    int route_index;             /* +0x24 -1 none */
    int pending_item;            /* +0x28 */
    int near_range;              /* +0x2c */
    int far_range;               /* +0x30 */
    unsigned int hit_colour;     /* +0x34 */
    int shadow;                  /* +0x38 shadow mode (verified: shadow_register) */
    float body_mass;             /* +0x3c the body's mass, answered to message 0x74 (verified: actor_create_body,
                                  * body_resolve_contact) */
    int unknown_40[3];           /* +0x40..+0x4b nothing reads them for a character (verified: no use) */
    void *script;                /* +0x4c */
    int script_count;            /* +0x50 */
    int script_cursor;           /* +0x54 */
    int script_mask;             /* +0x58 */
    struct NpcShootRow *shoot_row;   /* +0x5c Npc.shoot_row (verified: npc_state_shoot) */
    float fade_in;               /* +0x60 0..1, how faded in it is (verified: actor_tick_timers) */
    float cooldown;              /* +0x64 falls to 0 (verified: actor_tick_timers) */
    float step_radius;           /* +0x68 */
    int held_type;               /* +0x6c Npc.held_type: the held item's type (verified: npc_hold_item) */
    Actor *watched;              /* +0x70 */
    Actor *weapon;               /* +0x74 */
    Actor *forward_to;           /* +0x78 */
    Actor *notify;               /* +0x7c */
    float timer;                 /* +0x80 */
    Word wait_trigger;           /* +0x84 */
    int wait_flags;              /* +0x88 */
    int path_walk;               /* +0x8c nonzero: it walks its route, 0: it runs; set by message 0x3a (verified:
                                  * path_follow_step) */
    int last_hit_type;           /* +0x90 */
    Actor *best_light;           /* +0x94 the nearest light (verified: actor_select_lights) */
    Actor *second_light;         /* +0x98 the next one (verified) */
    int unknown_9c;              /* +0x9c nothing reads it for a character */
    int update_trigger;          /* +0xa0 */
    int lines[3];                /* +0xa4 */
    int recovers;                /* +0xb0 Npc.recovers: knocked down it gets up again; killed by the player it ends the
                                  * game (verified) */
    int arm_state;               /* +0xb4 Npc.arm_state (verified: npc_change_state) */
    void *leader;                /* +0xb8 the actor it follows when idle, 0 none (an Actor pointer) (verified:
                                  * npc_update) */
    int unknown_bc;              /* +0xbc nothing reads it for a character (verified: no use) */
    int voice;                   /* +0xc0 */
    int choice_args;             /* +0xc4 message 0x44's data, Npc.choice_args (verified: npc_message) */
    float stuck_timer;           /* +0xc8 */
} NpcData;

/* A shot's data block: the words this function reads. */
typedef struct ShotData {
    int unknown_00[11];          /* +0x00..+0x2b the ammo record's words 0 to 10 (ammo.h); not read here (verified) */
    float blast_far;             /* +0x2c */
    float blast_near;            /* +0x30 */
} ShotData;

#define BODY(a) ((Creature *)(a))->body
#define POSITION(a) ((a)->attach ? actor_target_position((a)->attach) : &(a)->pos)

/* o = the up axis of the actor's matrix, or of what it is attached to. */
static __inline__ void actor_up(RwV3d *o, Actor *a)
{
    if (a->attach)
        copy_vec3(o, &((RwMatrix *)path_point_position(a->attach))->up);
    else
        copy_vec3(o, &a->up);
}

/* The actor to blame for a hit: who the one that struck is attached to or belongs to, or itself. */
static __inline__ Actor *hit_source(Actor *attacker)
{
    if (attacker->attach && ((Attach *)attacker->attach)->parent)
        return ((Attach *)attacker->attach)->parent;
    if (attacker->owner)
        return attacker->owner;
    return attacker;
}

/* The three kinds 12 to 14. */
#define KIND_GUARD(k) ((k) >= 12 && (k) <= 14)

int npc_message(Actor *actor, Actor *sender, int message, int argument, void *reply)
{
    Npc *n = (Npc *)actor;
    NpcData *data = (NpcData *)ACTOR_DATA(actor);
    int *id = (int *)argument;
    float *fd = (float *)argument;

    if (!trigger_get(data->update_trigger) && message < 0x70)
        return 1;
    switch (message) {
    case 0x94:
        printf("FUCK!!!\n");
        actor_sound_stop(data->voice, 0.4f);
        actor_play_sound(0x112, actor, 0, 0.0f, 0.0f, 0);
        data->voice = -1;
        break;
    case 0x73:
        npc_remote_input(actor, id[0]);
        break;
    case MSG_HIT: {
        CreatureHit hit;
        PaddedVec place;
        Actor *blame;
        int joint;

        if (n->state == NPC_STATE_CROUCH) {
            data->stuck_timer = 0.0f;
            break;
        }
        if (data->kind == 20 || (actor->flags & 2))
            break;
        hit = *(CreatureHit *)argument;
        joint = 1001;
        if (hit.joint)
            joint = hit.joint;
        data->last_hit_type = hit.type;
        actor_joint_world_position(actor, joint, &place.v);
        blame = hit_source(sender);
        if (blame->kind == KIND_PLAYER)
            break;
        if (!(actor->flags2 & 0x40) && hit.type == 13)
            return 1;
        if (blame->kind == KIND_NPC) {
            int kind = ((Npc *)blame)->kind;

            if (!KIND_GUARD(kind) && kind != 20)
                return 1;
            if (hit.type != 4)
                return 1;
        } else if (hit.type != 4) {
            if (KIND_GUARD(data->kind) || data->kind == 20 || hit.type == 5) {
                RwRGBA colour __attribute__((aligned(16)));

                colour.blue = data->hit_colour & 0xff;
                colour.green = (data->hit_colour & 0xff00) >> 8;
                colour.red = (data->hit_colour & 0xff0000) >> 16;
                colour.alpha = 255;
                impact_sparks(&place.v, 6, 2.0f, 20, 4.905f, 0, 0, 0, 0);
                impact_sparks(&place.v, 12, 0.5f, 40, 0.98100007f, (unsigned char *)&colour, 0, 0, 1);
            } else if (effect_container) {
                effect_start(actor, effect_container->hit_effect, 0, 1, 0.3f, joint);
            }
        }
        if (n->health > 0) {
            int taken = actor_take_damage(actor, sender, hit.damage, hit.type, 0);

            if (!KIND_GUARD(data->kind))
                n->health += taken;
            if (n->health > 0) {
                int roll = rand_int_range(0, 100);

                if (n->state != NPC_STATE_MELEE && hit.type && (roll > 50 && roll < 80)) {
                    int clip = npc_hit_clip(actor, sender);

                    if (actor->anim->clip != clip)
                        actor_start_clip(actor, clip, 0x12);
                    n->state = NPC_STATE_HIT;
                }
                if (!(actor->flags2 & 0x40) && actor != controlled_actor) {
                    if (data->weapon) {
                        if (n->target != blame && blame->kind == KIND_CREATURE) {
                            n->target = blame;
                            n->state = NPC_STATE_ENGAGE;
                        }
                    } else {
                        n->target = blame;
                        if (n->state != NPC_STATE_KEEP_AWAY && n->state != NPC_STATE_CROUCH) {
                            n->state = NPC_STATE_KEEP_AWAY;
                            data->stuck_timer = 0.0f;
                        }
                    }
                }
                break;
            }
            n->health = 0;
            if (hit.type == 4 || (unsigned int)taken >= data->full_health) {
                PaddedVec from;
                PaddedVec spot;
                float far_range = 5.0f;
                float near_range = 1.0f;
                float distance;
                float scale;
                int count = hit.damage * 5 / (short)n->stats->start_health + 5;

                if (count > 10)
                    count = 10;
                copy_vec3(&from.v, POSITION(sender));
                if (sender->kind == KIND_AMMO) {
                    ShotData *shot = (ShotData *)ACTOR_DATA(sender);

                    if (shot->blast_far > 0.0f)
                        far_range = shot->blast_far;
                    if (shot->blast_near > 0.0f)
                        near_range = shot->blast_near;
                }
                if (!actor_joint_world_position(actor, hit.joint ? hit.joint : 1095, &spot.v)) {
                    RwV3d *at = POSITION(actor);
                    float rise = actor->height * 0.5f;
                    PaddedVec sum;
                    PaddedVec up_part;
                    PaddedVec up;

                    actor_up(&up.v, actor);
                    times_vec3(&up_part.v, &up.v, rise);
                    add_vec3(&sum.v, at, &up_part.v);
                    copy_vec3(&spot.v, &sum.v);
                }
                {
                    PaddedVec a;
                    PaddedVec b;

                    copy_vec3(&a.v, &spot.v);
                    copy_vec3(&b.v, &from.v);
                    distance = vec3_distance_inline(&a.v, &b.v);
                }
                if (distance < near_range)
                    scale = far_range;
                else if (far_range == near_range)
                    scale = far_range;
                else
                    scale = near_range + (distance - near_range) / (far_range - near_range);
                {
                    PaddedVec at;

                    copy_vec3(&at.v, &spot.v);
                    actor_spawn_gib_burst(scale, actor, &at.v, count);
                }
                if (actor == controlled_actor) {
                    actor->flags |= 0x1000008;
                    actor->flags |= 0x200000;
                    data->wait_flags = 0;
                    data->timer = 1.5f;
                    n->state_return = NPC_STATE_KNOCKDOWN;
                    n->state = NPC_STATE_WAIT;
                    data->wait_trigger = (Word)0;
                }
            } else {
                actor_start_clip(actor, 0x6c, 0x12);
                actor->flags |= 0x1000000;
                n->state = NPC_STATE_KNOCKDOWN;
                body_use_joint_sphere(actor);
            }
            if (actor->owner)
                actor_send_message(actor->owner, actor, 0x62, 0, 0);
            if (data->recovers && hit_source(sender)->kind == KIND_PLAYER)
                n->state = NPC_STATE_DEAD;
            npc_update(actor);
        }
        break;
    }
    case 0x2e:
        copy_vec3(&actor->pos, (RwV3d *)argument);
        actor->flags |= 0x2000000;
        if (BODY(actor) && ((void (**)(void *))BODY(actor))[2])
            ((void (**)(void *))BODY(actor))[2](BODY(actor));
        break;
    case 0x2f:
        copy_vec3(&actor->right, &((RwMatrix *)argument)->right);
        copy_vec3(&actor->up, &((RwMatrix *)argument)->up);
        copy_vec3(&actor->forward, &((RwMatrix *)argument)->at);
        break;
    case 0x2b:
        data->route_index = argument;
        debug_printf("Changing patrol id for %s to %d.\n", model_records[*(Word *)&actor->anim->group].name, argument);
        if (actor_route_to_node(actor, data->route_index)) {
            n->state = NPC_STATE_ROUTE;
            if (vec3_distance(POSITION(actor), &ACTOR_ROUTE_GOAL(actor)->pos) > ACTOR_ROUTE_GOAL(actor)->scale)
                script_run_actions(actor, ACTOR_ROUTE_NODE(actor)->actions, ACTOR_ROUTE_NODE(actor)->action_count, 8, 0);
            else
                script_run_actions(actor, ACTOR_ROUTE_GOAL(actor)->actions, ACTOR_ROUTE_GOAL(actor)->action_count, 1, 0);
        }
        break;
    case MSG_DELETE:
        actor_delete(actor);
        if (actor == controlled_actor) {
            actor_sound_stop(data->voice, 0.4f);
            data->voice = -1;
            actor_give_control(actor, 0);
        }
        break;
    case 0x29:
        if (actor != sender) {
            n->target = sender;
            actor_give_control(sender, actor);
            actor->owner = (Actor *)argument;
            if (data->kind != 12 && data->kind != 13)
                npc_take_item(actor, sender);
        }
        break;
    case 0x2a:
        if (actor == controlled_actor) {
            actor_sound_stop(data->voice, 0.4f);
            data->voice = -1;
            actor_give_control(actor, 0);
            n->state = NPC_STATE_IDLE;
        }
        break;
    case 0x1c:
        n->state = id[4] ? NPC_STATE_PATH_WALK : NPC_STATE_PATH_RUN;
        data->step_radius = fd[6];
        break;
    case 0x1d:
    case 0x1e:
        if (message == 0x1e)
            actor_start_clip(actor, id[0], 0x42);
        else
            actor_start_clip(actor, id[0], 2);
        if (n->state != NPC_STATE_ONE_SHOT) {
            if (n->state != NPC_STATE_SCRIPT)
                n->state_return = n->state;
            else
                n->state_return = NPC_STATE_IDLE;
        }
        n->state = NPC_STATE_ONE_SHOT;
        break;
    case 0x35:
        data->notify = sender;
        n->state = NPC_STATE_USE_7A;
        break;
    case 0x36:
        data->notify = sender;
        n->state = !argument ? NPC_STATE_USE_7B : NPC_STATE_USE_7B_ALT;
        break;
    case 0x37:
        data->notify = sender;
        n->state = NPC_STATE_USE_7D;
        break;
    case 0x34:
        data->script = *(void **)argument;
        data->script_count = id[1];
        data->script_cursor = id[3];
        data->script_mask = (int)((Word *)argument)[2];
        break;
    case 0x38:
        data->timer = fd[4];
        if (data->timer == 0.0f)
            data->timer = -(float)id[7];
        data->wait_flags = (int)((Word *)argument)[1];
        data->wait_trigger = ((Word *)argument)[3];
        n->state_return = n->state;
        n->state = NPC_STATE_WAIT;
        break;
    case 0x3c: {
        int line = id[3];
        int handle;

        cutscene_set_audio_index(line);
        handle = voice_over_play(line, 0, id[8] ? actor : 0);
        cutscene_set_current_actor((void *)handle);
        if (handle) {
            if (id[7])
                voice_fx_on(handle);
            else
                voice_fx_off(handle);
            if (id[4] && voice_lip_data(line, handle, (LipSync *)&talk_line))
                talk_line.speaker = actor;
            talk_line.active = id[5];
            data->voice = handle;
            data->wait_flags = (int)((Word *)argument)[1];
            talk_line.jaw_scale = fd[6];
            n->state_return = n->state;
            n->state = NPC_STATE_TALK;
        } else {
            data->wait_flags = 0;
            data->wait_trigger = (Word)255;
            n->state_return = n->state;
            n->state = NPC_STATE_WAIT;
            data->timer = 1.0f;
        }
        break;
    }
    case 0x6b:
        if (n->state == NPC_STATE_TALK) {
            int handle = data->voice;

            if (voice_over_is_playing(handle)) {
                if (id[0])
                    voice_fx_on(handle);
                else
                    voice_fx_off(handle);
            }
        }
        break;
    case 0x82: {
        int line = id[3];
        int handle;

        cutscene_set_audio_index(line);
        handle = voice_over_play(line, 0, id[8] ? actor : 0);
        cutscene_set_current_actor((void *)handle);
        if (handle) {
            if (id[7])
                voice_fx_on(handle);
            else
                voice_fx_off(handle);
            voice_lip_data(line, handle, (LipSync *)&talk_line);
            talk_line.speaker = actor;
            talk_line.active = id[5];
            talk_line.jaw_scale = fd[6];
        }
        break;
    }
    case MSG_MOVE_SPEED:
        if ((n->state >= NPC_STATE_RUN && n->state <= NPC_STATE_KEEP_AWAY) || actor->anim->clip == 0x2a)
            *fd = 2.0f;
        else if ((n->state >= NPC_STATE_BACK_STEP && n->state <= NPC_STATE_PATH_WALK && n->state != NPC_STATE_FOLLOW)
                 || actor->anim->clip == 0x29)
            *fd = 1.0f;
        else
            *fd = 0.0f;
        break;
    case MSG_CAN_TURN:
        if ((n->state >= NPC_STATE_RUN && n->state <= NPC_STATE_KEEP_AWAY) || actor->anim->clip == 0x2a)
            id[0] = 0;
        else if ((n->state >= NPC_STATE_BACK_STEP && n->state <= NPC_STATE_PATH_WALK && n->state != NPC_STATE_FOLLOW)
                 || actor->anim->clip == 0x29)
            id[0] = 0;
        else
            id[0] = 1;
        break;
    case 0x3a:
        data->path_walk = id[0];
        break;
    case 0x3b:
        n->target = (Actor *)argument;
        n->state = NPC_STATE_TURN_TO_TARGET;
        break;
    case 0x3d:
        copy_vec3(&n->move_target, (RwV3d *)argument);
        data->step_radius = fd[4];
        if (fd[5] < 0.5f)
            n->state = NPC_STATE_PATH_WALK;
        else
            n->state = NPC_STATE_PATH_RUN;
        break;
    case 0x3e:
        if (!(actor->flags & 0x1000001) && actor != controlled_actor) {
            copy_vec3(&n->move_target, (RwV3d *)argument);
            data->step_radius = fd[4];
            if (fd[5] < 0.5f)
                n->state = NPC_STATE_WALK_TO_POINT;
            else
                n->state = NPC_STATE_KEEP_AWAY_POINT;
        }
        break;
    case 0x3f:
    case 0x40:
        if (!npc_set_target(actor, (Actor *)argument)) {
            data->route_index = -1;
            npc_set_state(actor, NPC_STATE_IDLE);
        }
        break;
    case MSG_LOOK_AT:
        data->watched = (Actor *)argument;
        data->step_radius = 0.0f;
        break;
    case MSG_CHARACTER_TICK:
        if (data->watched) {
            if (data->step_radius > 0.0f && vec3_distance(POSITION(actor), POSITION(data->watched)) > data->step_radius)
                return 1;
            actor_aim_at_target(actor, data->watched, 0);
        }
        if (talk_line.levels && actor == talk_line.speaker)
            anim_lip_sync(actor->anim, (LipSync *)&talk_line);
        break;
    case 0x74:
        *fd = data->body_mass;
        break;
    case 0x44:
        if (argument)
            n->state = NPC_STATE_SCRIPT_STEP;
        else if (data->choice_args)
            n->state = NPC_STATE_IDLE;
        data->choice_args = argument;
        break;
    case 0x46:
        if (n->stats) {
            data->near_range = id[3];
            data->far_range = id[4];
            n->stats->near_range = data->near_range;
            n->stats->far_range = data->far_range;
            if (id[5])
                actor->flags2 |= 0x800;
            else
                actor->flags2 &= 0xfffff7ff;
        }
        break;
    case 0x49:
        id[0] = 1;
        if (reply)
            *(int *)reply = 0;
        break;
    case 9:
        if (n->state != NPC_STATE_ROUTE && !data->script)
            n->state = NPC_STATE_IDLE;
        break;
    case MSG_CHANGE_STATE:
        npc_change_state(actor, (NpcCommand *)argument);
        break;
    case MSG_CANCEL_ACTIONS:
        data->script = 0;
        n->state = NPC_STATE_IDLE;
        break;
    case 0x89:
        if ((n->state == NPC_STATE_WAIT || n->state == NPC_STATE_TALK) && !(data->wait_flags & 2)) {
            if (n->state == NPC_STATE_TALK)
                voice_over_stop(data->voice);
            npc_set_state(actor, n->state_return);
            data->wait_trigger = (Word)0;
            data->wait_flags = 0;
            data->timer = 0.0f;
        }
        break;
    case 0x18:
        npc_alert_flag = id[0];
        if (npc_alert_flag)
            n->state = NPC_STATE_RELOAD;
        break;
    case 0x50:
        data->lines[0] = id[3];
        data->lines[1] = id[4];
        data->lines[2] = id[5];
        break;
    case 0x2c:
        if (data->kind == 20 && sender->kind == KIND_PLAYER) {
            actor_send_message(actor, sender, 0x29, 0, 0);
        } else if ((data->lines[0] || data->lines[1] || data->lines[2])
                   && (!data->wait_trigger || !voice_over_is_playing(data->voice))) {
            int *lines = data->lines;
            int i = 0;
            int line;

            if (!data->lines[0]) {
                do {
                    i = rand() % 3;
                } while (!lines[i]);
            }
            line = lines[i];
            data->voice = voice_over_play(line, 0, 0);
            if (data->voice) {
                voice_fx_off(data->voice);
                voice_lip_data(line, data->voice, (LipSync *)&talk_line);
                talk_line.speaker = actor;
                talk_line.jaw_scale = 1.0f;
                talk_line.active = 0;
            }
            data->lines[0] = 0;
        }
        break;
    case MSG_IS_FIRING:
        id[0] = n->state == NPC_STATE_SHOOT;
        break;
    case 0x5b:
        id[0] = n->target == sender && (sender->class_flags & 4);
        break;
    case MSG_TAKE_ITEM: {
        Actor *item = (Actor *)argument;
        int joint;

        if (item && item->type == 0x117)
            joint = 2;
        else
            joint = (actor->type == 12 || actor->type == 13) ? 6 : 0x433;
        if (npc_hold_item(actor, item, joint)) {
            item->flags &= 0xfffffff7;
            item->flags &= 0xf7ffffff;
            if (reply)
                *(int *)reply = 1;
        }
        break;
    }
    case 0x76:
        data->leader = (void *)argument;
        if (n->state == NPC_STATE_FOLLOW && !argument)
            n->state = NPC_STATE_IDLE;
        break;
    case 0x41:
        n->state = NPC_STATE_IDLE;
        break;
    case 0x80:
        if (data->weapon && data->weapon->type == id[0])
            *(int *)reply = 1;
        break;
    case 0x83:
        *(int *)reply = data->last_hit_type == id[0];
        break;
    case MSG_PUSHED:
        if (sender == controlled_actor && actor->type != 12 && actor->type != 20 && !(actor->flags2 & 0x2000)
            && (n->state == NPC_STATE_IDLE || n->state == NPC_STATE_STEP_ASIDE || n->state == NPC_STATE_FOLLOW
                || (n->state == NPC_STATE_ONE_SHOT && !data->script && n->state_return == NPC_STATE_IDLE))
            && npc_choose_step_aside(actor, sender))
            n->state = NPC_STATE_STEP_ASIDE;
        break;
    case 0x86:
        if (id[3] != -1)
            n->health = id[3];
        if (id[4] != -1)
            data->full_health = id[4];
        if (id[5] != -1)
            data->full_armor = id[5];
        if (n->stats) {
            n->stats->start_health = data->full_health;
            n->stats->armor = data->full_armor;
        }
        break;
    case 0x87: {
        NpcCommand command;

        trigger_set(data->update_trigger, 1);
        data->route_index = -1;
        data->pending_item = -1;
        command.state = NPC_CMD_ITEM_UNHIDE;
        *(int *)command.weapon_type = 0;   /* 0: put the weapon away */
        npc_change_state(actor, &command);
        command.state = NPC_CMD_IDLE;
        npc_change_state(actor, &command);
        break;
    }
    case 0x88:
        if (data->lines[0] == id[0] || data->lines[1] == id[0] || data->lines[2] == id[0])
            *(int *)reply = 1;
        break;
    case MSG_SET_LISTENER:
        data->forward_to = (Actor *)argument;
        break;
    case MSG_FOOTSTEP:
        if (data->forward_to)
            actor_send_message(data->forward_to, actor, MSG_FOOTSTEP, argument, 0);
        break;
    case MSG_IS_DOWN:
        id[0] = n->state == NPC_STATE_DOWNED;
        break;
    case MSG_KNOCKBACK:
        *fd = 0.15f;
        break;
    default:
        return 0;
    }
    return 1;
}
