/* creature_message 0x1215d8: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since its vectors sit
 * in blocks of their own, its messages' words have types of their own, and the skipped-update test works the data
 * block's address out again, and it is built as C++).
 * The creature kind's message handler (Actor.message). Dispatches on the message number (7..0x93, a jump table at
 * 0x3f5e10): hits (10), state changes from scripts (0x1a..0x4d, 0x6a, 0x7d ...), voice lines and their lip sync,
 * queries that answer through the data record or the reply word, and so on. Returns 1 when handled, 0 for an unknown
 * message (and for some queries that cannot answer). Before the switch a boss model's own hook sees the message
 * first. Written from the disassembly; the roles of the messages are inferred from the port's notes. */
#define BUILT_AS_CXX
#include "creature_update.h"
#include "actor_kind.h"
#include "attach.h"
#include "path.h"
#include "creature.h"
#include "sound.h"
#include "anim_frames.h"
#include "maths.h"
#include "camera.h"
#include "world.h"
#include "model.h"
#include "npc.h"
#include "player.h"
#include "system.h"
#include "rand.h"
#include "anim.h"

/* A vector as the original keeps one: 16 bytes, the last word unused (inferred: the frame's slots, the actor's fields). */
typedef struct { RwV3d v; float unused; } __attribute__((aligned(16))) PaddedVec;

static __inline__ void copy_vec3(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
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

/* The first words of every kind's data block: only the two the skipped-update test reads. */
typedef struct BaseData {
    int model;                   /* +0x00 the block's first word, the model; not read here (verified: layout) */
    int section;
    int unknown_08[47];          /* +0x08 words this test does not read; they differ from kind to kind (verified: no
                                  * use found) */
    int always_update;           /* +0xc4 nonzero: its updates are never skipped (verified) */
} BaseData;

/* A message word that is not an int: some type of its own (inferred: only so do its loads and stores keep the
 * original's order). */
typedef enum { WORD_NONE = 0, WORD_LAST = 0x7fffffff } Word;

/* The creature's own data block at actor +0x168, only the words this function reads (creature.h names them). */
typedef struct CreatureData {
    int template_model;          /* +0x00 (+0x168) Creature.template_model; not read here (verified layout) */
    int section;                 /* +0x04 the world section it is in */
    unsigned int life_flags;     /* +0x08 (+0x170) Creature.life_flags */
    int template_type;           /* +0x0c (+0x174) Creature.template_type */
    int spawner;                 /* +0x10 (+0x178) Creature.spawner */
    int spawn_health;            /* +0x14 */
    int full_health;             /* +0x18 */
    int full_armor;              /* +0x1c */
    float sight;                 /* +0x20 (+0x188) Creature.view_angle; not read here (verified layout) */
    int route_index;             /* +0x24 -1 none */
    int weapon_decl;             /* +0x28 */
    int near_range;              /* +0x2c copied to the armour record's +0x14 (verified) */
    int far_range;               /* +0x30 copied to the armour record's +0x1c (verified) */
    unsigned int spray_colour;   /* +0x34 (+0x19c) Creature.spray_colour */
    int shadow_type;             /* +0x38 (+0x1a0) Creature.shadow_type */
    float mass;                  /* +0x3c the answer to message 0x74, the body's mass (verified) */
    int death_effect;            /* +0x40 (+0x1a8) Creature.death_effect */
    int burst_effect;            /* +0x44 (+0x1ac) Creature.burst_effect */
    int swap_model;              /* +0x48 (+0x1b0) Creature.swap_model */
    void *actions;               /* +0x4c */
    int actions_count;           /* +0x50 */
    int actions_cursor;          /* +0x54 */
    int actions_mask;            /* +0x58 */
    AttackRecord *attack;        /* +0x5c (+0x1c4) Creature.attack */
    char unknown_60[0x04];       /* +0x60 not read here */
    float stun_buildup;          /* +0x64 (+0x1cc) Creature.stun_buildup */
    float reach;                 /* +0x68 the radius / speed a walk state is given */
    int weapon_type;             /* +0x6c (+0x1d4) Creature.weapon_type; not read here (verified layout) */
    Actor *watched;              /* +0x70 */
    Actor *weapon;               /* +0x74 (+0x1dc) Creature.weapon; not read here (verified layout) */
    Actor *listener;             /* +0x78 */
    Actor *held_item;            /* +0x7c */
    float wait;                  /* +0x80 */
    Word hold_trigger;            /* +0x84 */
    int hold_flags;              /* +0x88 */
    int route_mode;              /* +0x8c */
    int last_hit_type;           /* +0x90 */
    int unknown_94[2];           /* +0x94 words this function does not read (verified: no use found) */
    int voice_handle;            /* +0x9c */
    int enable_flag;             /* +0xa0 */
    float gun_damage_scale;      /* +0xa4 (+0x20c) Creature.gun_damage_scale; not read here (verified layout) */
    int lines[3];                /* +0xa8 voice lines it can answer with */
    int regen_percent;           /* +0xb4 (+0x21c) Creature.regen_percent */
    int regen_amount;            /* +0xb8 (+0x220) Creature.regen_amount */
    int down_duration;           /* +0xbc (+0x224) Creature.down_duration */
    int down_hit_duration;       /* +0xc0 (+0x228) Creature.down_hit_duration */
    int always_update;           /* +0xc4 nonzero: its updates are never skipped (verified) */
    int formation_index;         /* +0xc8 (+0x230) Creature.formation_index */
    int gibbed;                  /* +0xcc (+0x234) Creature.gibbed */
    unsigned int ai_flags;       /* +0xd0 */
    int knock;                   /* +0xd4 the push's size (8.8) in the top half, its heading in the bottom */
    int knockdown_health;        /* +0xd8 (+0x240) Creature.knockdown_health; not read here (verified layout) */
    float knock_a;               /* +0xdc */
    float knock_b;               /* +0xe0 */
    AiRecord *ai;                /* +0xe4 */
    float timer;                 /* +0xe8 */
    Actor *ambush_target;        /* +0xec (+0x254) Creature.ambush_target; not read here (verified layout) */
    int phase;                   /* +0xf0 */
} CreatureData;

#define ROUTE_NODE(c) (*(PathNode **)&(c)->route_node)
#define POSITION(a) ((a)->attach ? actor_target_position((a)->attach) : &(a)->pos)
#define MATRIX(a) ((a)->attach ? path_point_position((a)->attach) : (RwMatrix *)&(a)->right)

/* o = the way an actor faces: its forward row, or that of what it is attached to. */
static __inline__ void actor_forward(RwV3d *o, Actor *a)
{
    if (a->attach)
        copy_vec3(o, &((RwMatrix *)path_point_position(a->attach))->at);
    else
        copy_vec3(o, &a->forward);
}

/* A world section's flag word, only the two bits tested here. */
static __inline__ int section_hidden(int section)
{
    int hidden = 0;

    if (section != -1)
        hidden = world_sections[section].flags & 0xa;
    return hidden;
}

int creature_message(Actor *actor, Actor *sender, int message, void *data, void *reply)
{
    Creature *c = (Creature *)actor;
    CreatureData *own = (CreatureData *)ACTOR_DATA(actor);
    int *id = (int *)data;
    float *fd = (float *)data;

    if (!trigger_get(own->enable_flag) || (c->state & CREATURE_STATE_DYING)) {
        if (message < 0x70)
            return 1;
    }
    if (own->ai && own->ai->mode == 3) {
        switch (c->anim->group) {
        case 0x57:
            if (boss57_state_message(c, boss_stage, sender, message, data, reply))
                return 1;
            break;
        case 0x5b:
            if (boss_message_hook(c, boss_stage, sender, message, data, reply))
                return 1;
            break;
        case 0x5e:
            if (boss_hit_message(c, boss_stage, sender, message, data, reply))
                return 1;
            break;
        case 0x58:
        case 0x5a:
        case 0x5c:
            break;
        }
    }
    switch (message) {
    case 0x93:
        if (id[3]) {
            creature_ignite(c, id[3], id[4], fd[5]);
        } else {
            void *entry = 0;

            if (creature_burn_find(c, &entry))
                creature_extinguish(entry);
        }
        break;
    case 0x73:
        creature_message_turn(c, id[0]);
        break;
    case MSG_HIT:
        if (!(c->flags & 2))
            creature_on_hit(c, sender, (CreatureHit *)data);
        break;
    case 0x14:
        if (c->health > 0 && (c->state == CREATURE_STATE_IDLE || c->state == CREATURE_STATE_ROUTE)) {
            void *node = data;

            if (!node)
                node = actor_nearest_path_node_toward(sender, actor);
            if (node) {
                c->route_goal = (RwV3d *)node;
                c->route_flags |= 0x20000000;
                ROUTE_NODE(c) = actor_nearest_path_node_toward(actor, sender);
                copy_vec3(&c->move_target, POSITION(sender));
                c->state = CREATURE_STATE_SEARCH;
            }
        }
        break;
    case 0x1a:
        c->flags &= 0xffbfffff;
        c->state = CREATURE_STATE_ROUTE_RUN;
        break;
    case 0x1b:
        c->flags &= 0xffbfffff;
        c->state = CREATURE_STATE_ROUTE_WALK;
        break;
    case 0x1c:
        if (id[5])
            c->state = CREATURE_STATE_MOVE_DIRECT;
        else
            c->state = id[4] ? CREATURE_STATE_WALK_PATH : CREATURE_STATE_RUN_PATH;
        own->reach = fd[6];
        break;
    case 0x1d:
    case 0x1e:
        if (message == 0x1e)
            actor_start_clip(actor, id[0], 0x42);
        else
            actor_start_clip(actor, id[0], 2);
        if (c->state != CREATURE_STATE_WAIT) {
            if (c->state != CREATURE_STATE_ACTIONS)
                c->prev_state = c->state;
            else
                c->prev_state = CREATURE_STATE_IDLE;
        }
        c->state = CREATURE_STATE_WAIT;
        if (reply && ((int *)reply)[4])
            creature_shake_slot_add(c, ((float *)reply)[6], ((float *)reply)[7], ((float *)reply)[8], ((float *)reply)[5]);
        break;
    case 0x2b:
        own->route_index = (int)data;
        debug_printf("Changing patrol id for %s to %d.\n", model_records[*(Word *)&c->anim->group].name, data);
        if (actor_route_to_node(actor, own->route_index)) {
            c->state = CREATURE_STATE_ROUTE;
            if (vec3_distance(POSITION(actor), c->route_goal) > ((PathNode *)c->route_goal)->scale)
                script_run_actions(actor, ((PathNode *)c->route_node)->actions, ((PathNode *)c->route_node)->action_count, 8, 0);
            else
                script_run_actions(actor, ((PathNode *)c->route_goal)->actions, ((PathNode *)c->route_goal)->action_count, 1, 0);
        }
        break;
    case 0x2e:
        copy_vec3(&c->pos, (RwV3d *)data);
        c->flags |= 0x2000000;
        if (c->body && ((void (**)(void *))c->body)[2])
            ((void (**)(void *))c->body)[2](c->body);
        break;
    case 0x2f:
        copy_vec3(&actor->right, &((RwMatrix *)data)->right);
        copy_vec3(&actor->up, &((RwMatrix *)data)->up);
        copy_vec3(&actor->forward, &((RwMatrix *)data)->at);
        break;
    case MSG_DELETE:
        actor_delete(actor);
        break;
    case 0x34:
        own->actions = *(void **)data;
        own->actions_count = id[1];
        own->actions_cursor = id[3];
        own->actions_mask = (int)((Word *)data)[2];
        break;
    case 0x38:
        own->wait = fd[4];
        if (own->wait == 0.0f)
            own->wait = -(float)id[7];
        own->hold_flags = (int)((Word *)data)[1];
        own->hold_trigger = ((Word *)data)[3];
        c->prev_state = c->state;
        c->state = CREATURE_STATE_WAIT_TRIGGER;
        break;
    case 0x3c: {
        int line = id[3];
        int handle = voice_over_play(line, 0, id[8] ? actor : 0);

        if (handle) {
            if (id[7])
                voice_fx_on(handle);
            else
                voice_fx_off(handle);
            if (id[4] && voice_lip_data(line, handle, (LipSync *)&creature_track))
                creature_track.creature = c;
            creature_track.talk_flag = id[5];
            own->voice_handle = handle;
            own->hold_flags = (int)((Word *)data)[1];
            creature_track.scale = fd[6];
            c->prev_state = c->state;
            c->state = CREATURE_STATE_VOICE;
        } else {
            own->hold_flags = 0;
            own->hold_trigger = (Word)255;
            c->prev_state = c->state;
            c->state = CREATURE_STATE_WAIT_TRIGGER;
            own->wait = 1.0f;
        }
        break;
    }
    case 0x6b:
        if (c->state == CREATURE_STATE_VOICE) {
            int handle = own->voice_handle;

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
        int handle = voice_over_play(line, 0, id[8] ? actor : 0);

        if (handle) {
            if (id[7])
                voice_fx_on(handle);
            else
                voice_fx_off(handle);
            voice_lip_data(line, handle, (LipSync *)&creature_track);
            creature_track.talk_flag = id[5];
            creature_track.scale = fd[6];
        }
        break;
    }
    case MSG_MOVE_SPEED:
        *fd = creature_alert_level(c);
        break;
    case 0x3a:
        own->route_mode = id[0];
        break;
    case 0x3b:
        c->target = (Actor *)data;
        c->state = CREATURE_STATE_TURN_TO_TARGET;
        break;
    case 0x3d:
        copy_vec3(&c->move_target, (RwV3d *)data);
        own->reach = fd[4];
        if (fd[5] < 0.5f)
            c->state = CREATURE_STATE_WALK_PATH;
        else
            c->state = CREATURE_STATE_RUN_PATH;
        break;
    case 0x3e:
        if (!(c->flags & 0x1000001)) {
            copy_vec3(&c->move_target, (RwV3d *)data);
            own->reach = fd[4];
            if (fd[5] < 0.5f)
                c->state = CREATURE_STATE_WALK_TO_POINT;
            else
                c->state = CREATURE_STATE_KEEP_AWAY;
        }
        break;
    case 0x3f:
    case 0x40:
        creature_attack_target(c, (Actor *)data);
        break;
    case 0x41:
        c->state = CREATURE_STATE_IDLE;
        break;
    case MSG_LOOK_AT:
        own->watched = (Actor *)data;
        own->reach = 0.0f;
        break;
    case MSG_CHARACTER_TICK:
        if (own->watched) {
            if (own->reach > 0.0f && vec3_distance(POSITION(actor), POSITION(own->watched)) > own->reach)
                return 1;
            actor_aim_at_target(actor, own->watched, 0);
        }
        if (creature_track.levels && c == creature_track.creature)
            anim_lip_sync(c->anim, (LipSync *)&creature_track);
        break;
    case 0x74:
        *fd = own->mass;
        break;
    case 0x46:
        if (c->armor) {
            own->near_range = id[3];
            own->far_range = id[4];
            c->armor->near_range = own->near_range;
            c->armor->far_range = own->far_range;
            own->route_index = -1;
            if (id[5])
                c->flags2 |= 0x800;
            else
                c->flags2 &= 0xfffff7ff;
        }
        break;
    case 0x49:
        *id = !(c->flags2 & 0x200);
        break;
    case 0x50:
        own->lines[0] = id[3];
        own->lines[1] = id[4];
        own->lines[2] = id[5];
        break;
    case 0x88:
        if (own->lines[0] == id[0] || own->lines[1] == id[0] || own->lines[2] == id[0])
            *(int *)reply = 1;
        break;
    case 0x2c:
        if ((own->lines[0] || own->lines[1] || own->lines[2])
            && (!own->hold_trigger || !voice_over_is_playing(own->voice_handle))) {
            int *lines = own->lines;
            int i = 0;

            if (!own->lines[0]) {
                do {
                    i = rand() % 3;
                } while (!lines[i]);
            }
            own->voice_handle = voice_over_play(lines[i], 0, 0);
            own->lines[0] = 0;
        }
        break;
    case 0x4c:
        if (trigger_get(own->enable_flag) && (c->state == CREATURE_STATE_IDLE || c->state == CREATURE_STATE_ROUTE)) {
            PaddedVec here;
            PaddedVec there;
            float reach;
            int near;

            copy_vec3(&here.v, POSITION(actor));
            copy_vec3(&there.v, POSITION(sender));
            reach = *fd * (float)c->armor->far_range / 30.0f;
            near = point_distance(&here.v, &there.v) < reach;
            if (near) {
                Actor *who = sender;

                if (sender->attach && ((Attach *)sender->attach)->parent)
                    who = ((Attach *)sender->attach)->parent;
                c->state = CREATURE_STATE_TURN_TO_POINT;
                copy_vec3(&c->move_target, POSITION(who));
            }
        }
        break;
    case 0x4d:
        if (!(c->flags & 0x4000) && c->health > 0) {
            PaddedVec from;

            copy_vec3(&from.v, POSITION(sender));
            c->flags |= 0x8000;
            c->state = CREATURE_STATE_KEEP_AWAY;
            copy_vec3(&c->move_target, &from.v);
            own->reach = *fd + actor->bounding_radius;
        }
        break;
    case MSG_SET_LISTENER:
        own->listener = (Actor *)data;
        break;
    case MSG_CHANGE_STATE:
        cts_change_actor_state(c, (StateCommand *)data);
        break;
    case MSG_CANCEL_ACTIONS:
        own->actions = 0;
        c->state = CREATURE_STATE_IDLE;
        break;
    case 0x89:
        if ((c->state == CREATURE_STATE_VOICE || c->state == CREATURE_STATE_WAIT_TRIGGER) && !(own->hold_flags & 2)) {
            if (c->state == CREATURE_STATE_VOICE)
                voice_over_stop(own->voice_handle);
            creature_set_state(c, c->prev_state);
            own->hold_trigger = (Word)0;
            own->hold_flags = 0;
            own->wait = 0.0f;
        }
        break;
    case 0x52:
        creature_go_to_ambush(c, 0);
        break;
    case 0x53:
        creature_attack_target(c, controlled_actor);
        break;
    case 0x54:
        if (!data) {
            own->ai = creature_ai_record(c->type, c->anim->group);
            c->anim->root_scale = 1.0f;
        } else {
            if (own->ai->info->flags & 2)
                own->ai = (AiRecord *)&creature_ai_alt_b;
            else
                own->ai = (AiRecord *)&creature_ai_alt_a;
            c->anim->root_scale = 0.0f;
        }
        break;
    case 0x55: {
        int *side = &((int *)own->ai->info)[1];
        int size = *side < 0 ? -*side : *side;

        if (!data)
            size = -size;
        *side = size;
        break;
    }
    case 0x56:
        if (data)
            own->ai = (AiRecord *)&creature_ai_alt_c;
        else
            own->ai = creature_ai_record(c->type, c->anim->group);
        break;
    case 0x68:
        creature_go_to_ambush(c, (Actor *)data);
        break;
    case MSG_HEAL:
        if (c->health < c->armor->max_health && c->health > 0) {
            int more = c->health + (int)data;

            c->health = more < c->armor->max_health ? more : c->armor->max_health;
            actor_send_message(sender, actor, 0x22, 0, 0);
        } else {
            actor_send_message(sender, actor, 0x23, 0, 0);
        }
        break;
    case MSG_IS_FIRING:
        *id = c->state == CREATURE_STATE_MELEE;
        break;
    case 0x5b:
        *id = c->target == sender && (sender->class_flags & 3);
        break;
    case MSG_SET_ARMOR:
        own->full_armor = (int)data;
        c->armor->armor = (int)data;
        break;
    case MSG_TICK_VETO: {
        BaseData *base = (BaseData *)ACTOR_DATA(actor);
        PaddedVec here;
        int camera;

        copy_vec3(&here.v, POSITION(actor));
        here.v.y += MATRIX(actor)->up.y >= 0.0f ? 1.0f : -1.0f;
        base->section = world_section_at_fn(&here.v, base->section);
        camera = camera_section(&game_camera);
        if (base->always_update || camera == -1)
            *id = 0;
        else if (!section_hidden(base->section))
            *id = 1;
        else
            *id = 0;
        break;
    }
    case 0x36:
        own->held_item = sender;
        c->state = !data ? CREATURE_STATE_USE_ITEM : CREATURE_STATE_USE_ITEM_ALT;
        break;
    case 0x7d:
        if ((int)data == 4) {
            own->spawn_health = (int)reply;
            c->health = own->spawn_health;
        }
    case 0x4f:
        if (!(c->state & CREATURE_STATE_DYING) && c->state != CREATURE_STATE_WEAPON_USE && c->anim->clip != 0x62) {
            c->prev_state = c->state;
            c->state = CREATURE_STATE_WEAPON_USE;
            own->held_item = sender;
        }
        break;
    case MSG_PICK_UP:
        own->held_item = sender;
        c->state = CREATURE_STATE_WEAPON_USE;
        break;
    case 0x83:
        *(int *)reply = own->last_hit_type == id[0];
        break;
    case 0x4b:
        if (c->state == CREATURE_STATE_MELEE)
            own->ai_flags |= 0x20;
        break;
    case MSG_NOT_FLAG:
        if ((c->flags2 & 0x400) && rand_int_range(0, 100) < 40)
            *id = 0;
        else
            *id = !(c->flags & 8);
        break;
    case MSG_PUSHED:
        if (sender->kind == KIND_CREATURE && c->target == ((Creature *)sender)->target && c->state == CREATURE_STATE_ATTACK)
            own->ai_flags |= 0x40;
        break;
    case 0x86:
        if (id[3] != -1)
            c->health = id[3];
        if (id[4] != -1)
            own->full_health = id[4];
        if (id[5] != -1)
            own->full_armor = id[5];
        if (c->armor) {
            c->armor->max_health = own->full_health;
            c->armor->armor = own->full_armor;
        }
        break;
    case 0x87: {
        StateCommand command;

        trigger_set(own->enable_flag, 1);
        own->route_index = -1;
        own->weapon_decl = -1;
        command.command = STATE_COMMAND_15;
        *(int *)command.weapon_type = 0;
        cts_change_actor_state(c, &command);
        command.command = STATE_COMMAND_LEAVE_GUARD;
        cts_change_actor_state(c, &command);
        break;
    }
    case 0x66:
        if (c->state == CREATURE_STATE_SELF_DESTRUCT) {
            PaddedVec way;
            PaddedVec throw_way;

            actor_forward(&way.v, sender);
            scale_vec3(&way.v, &way.v, 5.0f);
            copy_vec3(&throw_way.v, &way.v);
            weapon_lob_for_creature(own->timer, 1.5f, 2.5f, c, &throw_way.v, 20, 5, 1);
        } else if (!(c->state & CREATURE_STATE_UNINTERRUPTIBLE) && own->ai->mode != 3) {
            PaddedVec way;
            float push;
            float side;
            unsigned short size;
            short heading;
            int clip = creature_side_hit_clip(c, sender);

            if (!clip) {
                clip = creature_light_hit_clip(c);
                if (!clip)
                    break;
                c->state = CREATURE_STATE_STAGGER;
            } else {
                c->state = CREATURE_STATE_SIDE_HIT;
            }
            actor_start_clip(actor, clip, 0x12);
            c->anim->upper_playing = 0;
            actor_forward(&way.v, sender);
            way.v.y = 0.0f;
            vec3_normalize_inline(&way.v);
            {
                int strength = 0;

                push = 0.1f;
                if (data)
                    strength = id[0];
            own->knock_b = own->knock_a = (float)strength;
            }
            actor_send_message(sender, actor, MSG_KNOCKBACK, (int)&push, 0);
            push *= c->armor->knockback_scale;
            size = (int)(push * 256.0f);
            heading = (int)(atan2f(way.v.x, way.v.z) * 2048.0f / 6.2831855f) + 0x600;
            {
                PaddedVec a;
                PaddedVec b;
                PaddedVec a2;
                PaddedVec b2;
                PaddedVec a3;
                PaddedVec b3;

                actor_forward(&a.v, actor);
                actor_forward(&b.v, sender);
                side = a.v.x * b.v.x;
                actor_forward(&a2.v, actor);
                actor_forward(&b2.v, sender);
                side += a2.v.y * b2.v.y;
                actor_forward(&a3.v, actor);
                actor_forward(&b3.v, sender);
                if (side + a3.v.z * b3.v.z >= 0.0f)
                    heading = -heading;
            }
            own->knock = (size << 16) + heading;
        }
        break;
    case MSG_MODEL_SCALE:
        if (c->type == 0x1a)
            *fd *= rand_float_range(0.95f, 1.0f);
        break;
    case 0x6a:
        if (c->state == CREATURE_STATE_PATROL_ATTACK) {
            if (id[0] == -1) {
                own->route_index = id[0];
                c->state = CREATURE_STATE_IDLE;
                break;
            }
            if (id[0] == own->route_index)
                break;
        } else if (c->state == CREATURE_STATE_WEAPON_USE) {
            if (id[0] == own->route_index)
                break;
        }
        own->route_index = id[0];
        c->state = CREATURE_STATE_PATROL_ATTACK;
        own->phase = 0;
        break;
    case MSG_FOOTSTEP:
        if (own->listener)
            actor_send_message(own->listener, actor, MSG_FOOTSTEP, (int)data, 0);
        break;
    case 0x6d: {
        PaddedVec to;

        copy_vec3(&to.v, (RwV3d *)data);
        creature_leap_attack(actor, &to.v);
        break;
    }
    case 0x8c:
        boss_stage = id[0];
        break;
    case MSG_IS_DOWN:
        *id = creature_is_down(c);
        break;
    case MSG_CAN_TURN:
        if (creature_alert_level(c) > 0.0f)
            *id = 0;
        else if (c->anim->clip == 0xa9)
            *id = 0;
        else if (anim_clip_lookup(0x12, c->anim->group))
            *id = 1;
        else
            *id = 0;
        break;
    case 0x92:
        own->ai_flags = (own->ai_flags & 0xffff0fff) | id[0];
        break;
    default:
        return 0;
    case MSG_LOOK_POINT:
        if (c->type == 0x38) {
            if (data) {
                PaddedVec here;

                copy_vec3(&here.v, POSITION(actor));
                copy_vec3((RwV3d *)data, &here.v);
                ((RwV3d *)data)->y = here.v.y + actor->box_centre_y;
            }
        } else {
            void *frame = anim_find_frame_by_id(c->anim, 1001);

            if (!frame)
                return 0;
            frame_world_position(frame, (RwV3d *)data);
        }
        break;
    case MSG_AIM_POINT:
        if (c->type == 0x38) {
            if (data) {
                PaddedVec here;

                copy_vec3(&here.v, POSITION(actor));
                copy_vec3((RwV3d *)data, &here.v);
                ((RwV3d *)data)->y = here.v.y + actor->box_centre_y;
            }
        } else {
            if (creature_is_down(c)) {
                copy_vec3((RwV3d *)data, POSITION(actor));
                ((RwV3d *)data)->y += 0.25f;
            } else {
                return 0;
            }
        }
        break;
    }
    return 1;
}
