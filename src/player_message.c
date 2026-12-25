/* player_message 0x13f878: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since its cases stand in
 * the original's order, its data is read through its own base, and the player goes by one name, and it is built as
 * C++).
 * The player's message handler. A dead player (no hit points) answers only messages 0x70 and up and 0x73. Each case
 * sets his state, fields or answers (data = the message's block, reply = where an answer goes); the cases are noted
 * by message number. Unlisted messages return 0, handled ones 1. 2026-11-20: its six register pins and an empty asm
 * dropped by the owner's rule of 2026-11-19; match_check.py: NO MATCH, 958 words differ (936 with them);
 * swap_check.py SAME without them. */
#define BUILT_AS_CXX
#include "player.h"
#include "actor_kind.h"
#include "attach.h"
#include "inventory.h"
#include "cutscene.h"
#include "anim_frames.h"
#include "sound.h"
#include "system.h"
#include "body.h"
#include "script_actions.h"
#include "screen.h"
#include "item.h"
#include "camera_track.h"
#include "path.h"
#include "npc.h"
#include "creature.h"
#include "maths.h"
#include "weapon.h"

/* the original reaches these gp-relative: this file's own data (OWN; scripts/own_fix.py, 2026-11-21) */
OWN(0x40f748, int player_fire_flags);
OWN(0x40f75c, Actor *talk_owner);
OWN(0x40f764, float player_timer_764);


/* A vector as the original keeps one: 16 bytes, the last word unused (inferred: the frame's slots, the actor's fields). */
typedef struct { RwV3d v; float unused; } __attribute__((aligned(16))) PaddedVec;

static __inline__ void copy_vec3(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

/* A message word that is not an int: some type of its own (inferred: only so do its loads and stores keep the
 * original's order; creature_message has the same). */
typedef enum { WORD_NONE = 0, WORD_LAST = 0x7fffffff } Word;

/* The player's own data block at actor +0x168, only the words this function reads (player.h names them). */
typedef struct PlayerData {
    int template_model;          /* +0x00 Player.template_model (verified) */
    int world_section;           /* +0x04 the world section (verified) */
    unsigned int draw_flags;     /* +0x08 KIND_DATA_ bits (verified: actor_draw) */
    int unknown_0c[2];           /* +0x0c type and spawner words; nothing reads them for the player */
    int spawn_health;               /* +0x14 Player.spawn_health: health at spawn and in saves (verified: player_init) */
    int full_health;             /* +0x18 */
    int full_armor;              /* +0x1c */
    float sight;                 /* +0x20 Player.view_angle (verified: player_init) */
    int route_index;             /* +0x24 -1 none */
    int carried_item;            /* +0x28 */
    int near_range;              /* +0x2c */
    int far_range;               /* +0x30 */
    unsigned int hit_colour;     /* +0x34 Player.hit_colour (verified) */
    int shadow;                  /* +0x38 shadow mode (verified) */
    float body_mass;             /* +0x3c the body's mass, answered to message 0x74 (verified: actor_create_body,
                                  * body_resolve_contact) */
    int unknown_40[3];           /* +0x40..+0x4b nothing reads them for the player (verified: no use) */
    void *script;                /* +0x4c */
    int script_count;            /* +0x50 */
    int script_cursor;           /* +0x54 */
    int script_flags;            /* +0x58 */
    int unknown_5c;              /* +0x5c nothing reads it for the player */
    float fade_in;               /* +0x60 0..1, how faded in it is (verified: actor_tick_timers) */
    float cooldown;              /* +0x64 falls to 0 (verified: actor_tick_timers) */
    float step_radius;           /* +0x68 */
    int weapon_type;             /* +0x6c */
    Actor *watched;              /* +0x70 Player.watched (verified: player_message) */
    Weapon *weapon;              /* +0x74 */
    Actor *listener;             /* +0x78 */
    Actor *item;                 /* +0x7c */
    float timer;                 /* +0x80 */
    Word wait_trigger;           /* +0x84 */
    int wait_flags;              /* +0x88 */
    int path_walk;               /* +0x8c nonzero: he walks his route, 0: he runs; set by message 0x3a (verified:
                                  * player_state_machine, path_follow_step) */
    int last_hit_type;           /* +0x90 */
    Actor *best_light;           /* +0x94 the nearest light (verified: actor_select_lights) */
    Actor *second_light;         /* +0x98 the next one (verified) */
    int voice_over;              /* +0x9c */
    int armed;                   /* +0xa0 */
    int upper_request;           /* +0xa4 */
    int choice_args;             /* +0xa8 message 0x44's data, Player.choice_args (verified: player_message) */
    int unknown_ac[4];           /* +0xac..+0xbb nothing reads them (verified: no use) */
    int charges;                 /* +0xbc armour charges */
    int has_armor;               /* +0xc0 */
} PlayerData;

/* The talk record: the lip-sync words, and what player.h names talk_active, talk_voice and talk_scale. */
typedef struct Talk {
    int active;
    int step;                    /* +0x04 LipSync.step (verified: voice_lip_data) */
    int length;                  /* +0x08 LipSync.length (verified) */
    int sound_handle;            /* +0x0c LipSync.handle (verified) */
    int unknown_10;              /* +0x10 nothing reads or writes it (verified: no use) */
    int voice;                   /* +0x14 */
    float scale;                 /* +0x18 */
} Talk;
#define TALK ((Talk *)&talk_active)

/* An actor's two flag words read as single bits (one 64-bit load). */
typedef struct FlagBits {
    unsigned long bit_0 : 1;
    unsigned long unknown_1 : 1; /* bit 1 of flags: not read here (verified) */
    unsigned long bit_2 : 1;
    unsigned long bit_3 : 1;
    unsigned long unknown_4 : 29;   /* the bits between flags bit 3 and flags2 bit 1: not read here (verified) */
    unsigned long bit_33 : 1;    /* flags2 0x02 */
    unsigned long unknown_34 : 30;   /* flags2 bits 2 to 31: not read here (verified) */
} FlagBits;
#define FLAG_BITS(a) ((FlagBits *)&(a)->flags)

#define TABLES ((struct ItemAndWeaponTables *)item_table)
#define BODY(a) ((Creature *)(a))->body
#define POSITION(a) ((a)->attach ? actor_target_position((a)->attach) : &(a)->pos)
#define MATRIX(a) ((a)->attach ? path_point_position((a)->attach) : (RwMatrix *)&(a)->right)

/* Who an actor is attached to, 0 if nobody. */
static __inline__ Actor *holder_of(Actor *a)
{
    if (a->attach)
        return ((Attach *)a->attach)->parent;
    return 0;
}

/* The same, but for an attachment whose flag 4 is set. */
static __inline__ Actor *carrier_of(Actor *a)
{
    Attach *attach = (Attach *)a->attach;

    if (!attach)
        return 0;
    if (attach->flags & 4)
        return 0;
    return attach->parent;
}

/* o = a - b, a component at a time. */
static __inline__ void sub_plain(RwV3d *o, RwV3d *a, RwV3d *b)
{
    o->x = a->x - b->x;
    o->y = a->y - b->y;
    o->z = a->z - b->z;
}

#define SMALLER(a, b) ((a) < (b) ? (a) : (b))

int player_message(Player *p, Actor *sender, int message, void *argument, void *reply)
{
    PlayerData *data = (PlayerData *)ACTOR_DATA(p);
    int *id = (int *)argument;
    float *fd = (float *)argument;

    if (p->health <= 0 && message != 0x73 && message < 0x70)
        return 1;
    switch (message) {
    case 0x73:
        player_aim_and_fire(p, id[0]);
        break;
    case MSG_PICK_UP:
        if (p->state == PLAYER_IDLE) {
            data->item = sender;
            p->state = PLAYER_PICKUP_ITEM;
        }
        break;
    case 0x1f:
        player_equip_weapon(p, (Weapon *)argument);
        break;
    case 0xb:
        p->actor.anim->state = UPPER_FIRE;
        break;
    case MSG_HIT:
        player_on_hit(p, sender, (int *)argument, (int *)reply);
        break;
    case 0x11:
        if (sender == holder_of((Actor *)argument)) {
            data->item = (Actor *)argument;
            p->state = PLAYER_PICKUP_WEAPON;
        }
        break;
    case 0x15:
        if (!carrier_of(&p->actor)) {
            attach_to_actor(&p->actor, sender);
        } else {
            PaddedVec apart;

            sub_plain(&apart.v, POSITION(&p->actor), (RwV3d *)argument);
            if (apart.v.x * apart.v.x + apart.v.y * apart.v.y + apart.v.z * apart.v.z <= 6.25f) {
                actor_detach_stub(&p->actor);
                actor_set_position(&p->actor, (RwV3d *)argument, MATRIX(&p->actor));
            }
        }
        break;
    case 0x18: {
        int index = data->weapon_type - WEAPON_FIRST_TYPE;
        int count = id[0];

        if (sender->type == 0x120 || sender->type == 0x121) {
            weapon_rows[index].pending_reload = count;
            p->actor.anim->fire_mode = 0x18;
        } else {
            count = SMALLER(TABLES->ammo_reserve[index], count);
            if (count) {
                TABLES->ammo_reserve[index] -= count;
                weapon_rows[index].pending_reload = count;
                p->actor.anim->fire_mode = 0x18;
            }
        }
        break;
    }
    case 0x5f:
        if (TABLES->ammo_reserve[sender->type - WEAPON_FIRST_TYPE] > 0)
            id[0] = 1;
        else
            id[0] = 0;
        break;
    case MSG_HEAL: {
        short old = p->health;

        if (p->health < data->full_health) {
            p->health = SMALLER(p->health + (int)argument, data->full_health);
            player_last_heal = p->health - old;
            actor_send_message(sender, &p->actor, 0x22, 0, 0);
        } else {
            actor_send_message(sender, &p->actor, 0x23, 0, 0);
        }
        break;
    }
    case 9:
        if (p->state != PLAYER_FOLLOW_PATH && !data->script) {
            data->armed = 0;
            p->state = PLAYER_IDLE;
            p->actor.anim->state = UPPER_HOLD;
            p->actor.speed = 0.0f;
            player_aim_flag_730 = PLAYER_AIM_OFF;
        }
        break;
    case 0x1a:
        p->actor.flags &= 0xffbfffff;
        p->state = PLAYER_PATH_RUN;
        break;
    case 0x1b:
        p->actor.flags &= 0xffbfffff;
        p->state = PLAYER_PATH_WALK;
        break;
    case 0x1c:
        p->state = id[4] ? PLAYER_MOVE_WALK : PLAYER_MOVE_RUN;
        data->step_radius = fd[6];
        break;
    case 0x1d:
    case 0x1e: {
        int clip = id[0];

        if (clip == PLAYER_USE_MEDIUM_CLIP && actor_is_weapon((Actor *)data->weapon))
            clip = PLAYER_USE_MEDIUM_RIFLE_CLIP;
        if (message == 0x1e)
            actor_start_clip(&p->actor, clip, 0x42);
        else
            actor_start_clip(&p->actor, clip, 2);
        if (p->state != PLAYER_ONESHOT_CLIP && p->state != PLAYER_UPPER_ONCE) {
            if (p->state != PLAYER_SCRIPTED)
                p->state_return = p->state;
            else
                p->state_return = PLAYER_IDLE;
        }
        if (clip == PLAYER_USE_MEDIUM_RIFLE_CLIP)
            p->state = PLAYER_UPPER_ONCE;
        else
            p->state = (clip >= 272 && clip <= 300) ? PLAYER_UPPER_ONCE : PLAYER_ONESHOT_CLIP;
        break;
    }
    case MSG_SET_ARMOR:
        data->has_armor = (int)argument;
        break;
    case 0x8e:
        if (data->has_armor) {
            Actor *item = item_template_find(0x14a);
            int old = data->charges;
            int most = ACTOR_FIELD(item, int, 0x3c);
            int now = old + (int)argument;

            player_last_ammo = old;
            if (now < most)
                most = now;
            data->charges = most;
            player_last_ammo = most - old;
            if (reply) {
                *(int *)reply = player_last_ammo;
                if (data->charges != old)
                    actor_play_sound(ACTOR_FIELD(item, int, 0x40), 0, 0, 0.0f, 0.0f, 0);
                else
                    voice_over_play(0x49d, 0, 0);
            }
        }
        break;
    case 0x86:
        if (id[3] != -1)
            p->health = id[3];
        if (id[4] != -1)
            data->full_health = id[4];
        if (id[5] != -1)
            data->full_armor = id[5];
        if (id[6] != -1)
            data->charges = id[6];
        if (p->stats) {
            p->stats[0] = data->full_health;
            p->stats[1] = data->full_armor;
        }
        break;
    case 0x2e:
        copy_vec3(&p->actor.pos, (RwV3d *)argument);
        p->actor.flags |= 0x2000000;
        if (BODY(&p->actor) && ((void (**)(void *))BODY(&p->actor))[2])
            ((void (**)(void *))BODY(&p->actor))[2](BODY(&p->actor));
        break;
    case 0x2f:
        copy_vec3(&p->actor.right, &((RwMatrix *)argument)->right);
        copy_vec3(&p->actor.up, &((RwMatrix *)argument)->up);
        copy_vec3(&p->actor.forward, &((RwMatrix *)argument)->at);
        break;
    case MSG_SET_LISTENER:
        data->listener = (Actor *)argument;
        break;
    case 0x35:
    case 0x36:
    case 0x37:
        data->item = sender;
        if (message == 0x36) {
            actor_start_clip(&p->actor, actor_is_weapon((Actor *)data->weapon) ? PLAYER_USE_MEDIUM_RIFLE_CLIP
                                                                           : PLAYER_USE_MEDIUM_CLIP, 0x12);
            p->state = argument ? PLAYER_USE_MEDIUM : PLAYER_USE_MEDIUM_ALT;
        } else {
            player_start_weapon_draw_or_stow(p, message == 0x35 ? PLAYER_USE_HIGH : PLAYER_USE_LOW, 0);
        }
        break;
    case 0x34:
        data->script = *(void **)argument;
        data->script_count = id[1];
        data->script_cursor = id[3];
        data->script_flags = (int)((Word *)argument)[2];
        break;
    case 0x38:
        data->timer = fd[4];
        if (data->timer == 0.0f)
            data->timer = -(float)id[7];
        data->wait_flags = (int)((Word *)argument)[1];
        data->wait_trigger = ((Word *)argument)[3];
        p->state_return = p->state;
        p->state = PLAYER_WAIT;
        break;
    case 0x3c: {
        int line = id[3];
        int handle;

        cutscene_set_audio_index(line);
        handle = voice_over_play(line, 0, id[8] ? &p->actor : 0);
        cutscene_set_current_actor((void *)handle);
        if (handle) {
            if (id[7])
                voice_fx_on(handle);
            else
                voice_fx_off(handle);
            if (id[4])
                voice_lip_data(line, handle, (LipSync *)TALK);
            TALK->voice = id[5];
            data->voice_over = handle;
            data->wait_flags = (int)((Word *)argument)[1];
            TALK->scale = fd[6];
            p->state_return = p->state;
            p->state = PLAYER_VOICE_WAIT;
        } else {
            data->wait_flags = 0;
            data->wait_trigger = (Word)255;
            p->state_return = p->state;
            p->state = PLAYER_WAIT;
            data->timer = 1.0f;
        }
        break;
    }
    case 0x6b:
        if (p->state == PLAYER_VOICE_WAIT) {
            int handle = data->voice_over;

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
        handle = voice_over_play(line, 0, id[8] ? &p->actor : 0);
        cutscene_set_current_actor((void *)handle);
        if (handle) {
            if (id[7])
                voice_fx_on(handle);
            else
                voice_fx_off(handle);
            voice_lip_data(line, handle, (LipSync *)TALK);
            TALK->voice = id[5];
            TALK->scale = fd[6];
        }
        break;
    }
    case 0x2b:
        data->route_index = (int)argument;
        debug_printf("Changing patrol id for %s to %d.\n", model_records[*(Word *)&p->actor.anim->group].name, argument);
        if (actor_route_to_node(&p->actor, data->route_index)) {
            p->state = PLAYER_FOLLOW_PATH;
            if (vec3_distance(POSITION(&p->actor), &ACTOR_ROUTE_GOAL(&p->actor)->pos) > ACTOR_ROUTE_GOAL(&p->actor)->scale)
                script_run_actions(&p->actor, ACTOR_ROUTE_NODE(&p->actor)->actions, ACTOR_ROUTE_NODE(&p->actor)->action_count, 8, 0);
            else
                script_run_actions(&p->actor, ACTOR_ROUTE_GOAL(&p->actor)->actions, ACTOR_ROUTE_GOAL(&p->actor)->action_count, 1, 0);
        }
        break;
    case MSG_MOVE_SPEED:
        *fd = player_move_speed(p);
        break;
    case MSG_CAN_TURN:
        id[0] = (double)player_move_speed(p) < 1e-6;
        break;
    case 0x3a:
        data->path_walk = id[0];
        break;
    case 0x3b:
        p->target = (Actor *)argument;
        p->state = PLAYER_TURN_TO_ACTOR;
        break;
    case MSG_LOOK_AT:
        data->watched = (Actor *)argument;
        data->step_radius = 0.0f;
        break;
    case MSG_CHARACTER_TICK: {
        Actor *aim = data->watched;

        if (data->armed) {
            aim = p->target;
            if (!aim || ACTOR_HEALTH(aim) <= 0) {
                p->target = 0;
                aim = player_find_lock_target(p, 0, ((float *)p->stats)[8], 4, 0);
                p->target = aim;
                if (aim)
                    player_empty_hook(p);
            }
        } else if (aim && data->step_radius > 0.0f && vec3_distance(POSITION(&p->actor), POSITION(aim)) > data->step_radius) {
            aim = 0;
        }
        actor_aim_at_target(&p->actor, p->state != PLAYER_ONESHOT_CLIP ? aim : 0, data->armed);
        if (TALK->active)
            anim_lip_sync(p->actor.anim, (LipSync *)TALK);
        break;
    }
    case 0x74:
        *fd = data->body_mass;
        break;
    case 0x44:
        if (argument)
            p->state = PLAYER_SCRIPT_ACTIONS;
        else if (data->choice_args)
            p->state = PLAYER_IDLE;
        data->choice_args = (int)argument;
        break;
    case MSG_IS_DOWN:
        id[0] = p->state == PLAYER_STUNNED || p->state == PLAYER_DEAD;
        break;
    case 0x49:
        if (sender == talk_owner) {
            id[0] = 0;
            player_timer_764 = 0.1f;
            talk_owner = 0;
        } else {
            id[0] = 0;
            if (talk_owner && (FLAG_BITS(talk_owner)->bit_0 || FLAG_BITS(talk_owner)->bit_2 || FLAG_BITS(talk_owner)->bit_3
                               || FLAG_BITS(talk_owner)->bit_33))
                talk_owner = 0;
            if (talk_owner) {
                int answer = 0;

                actor_send_message(talk_owner, 0, MSG_TICK_VETO, (int)&answer, 0);
                if (answer)
                    talk_owner = 0;
            }
            if (!talk_owner && player_timer_764 <= 0.0f) {
                if (!talk_next || talk_next == sender) {
                    talk_owner = sender;
                    ((Word *)argument)[0] = (Word)1;
                    talk_next_tick = 0;
                } else if (talk_next_tick) {
                    int gap = talk_next_tick - update_counter;

                    if ((gap < 0 ? -gap : gap) > 1)
                        talk_next = 0;
                } else {
                    talk_next_tick = update_counter;
                }
            } else if (talk_owner) {
                talk_next = sender;
            }
        }
        if (reply)
            *(Actor **)reply = talk_owner;
        break;
    case 0x4a:
        if (sender == talk_owner) {
            talk_owner = 0;
            if (p->state == PLAYER_STUNNED || p->state == PLAYER_DEAD)
                player_timer_764 = 1.0f;
            else
                player_timer_764 = 0.1f;
        }
        break;
    case MSG_CHANGE_STATE:
        player_change_state(p, (PlayerCommand *)argument);
        break;
    case MSG_CANCEL_ACTIONS:
        data->script = 0;
        p->state = PLAYER_IDLE;
        break;
    case 0x89:
        if ((p->state == PLAYER_WAIT || p->state == PLAYER_VOICE_WAIT) && !(data->wait_flags & 2)) {
            if (p->state == PLAYER_VOICE_WAIT)
                voice_over_stop(data->voice_over);
            player_end_state(p, p->state_return);
            data->wait_trigger = (Word)0;
            data->wait_flags = 0;
            data->timer = 0.0f;
        }
        break;
    case MSG_IS_FIRING:
        id[0] = player_fire_flags != 0;
        break;
    case 0x5b:
        id[0] = p->target == sender && (sender->class_flags & 4);
        break;
    case 0x80:
        if (data->weapon && data->weapon->actor.type == id[0])
            *(int *)reply = 1;
        break;
    case 0x83:
        *(int *)reply = data->last_hit_type == id[0];
        break;
    case 0x10:
        if (inventory_find(sender->type)) {
            data->item = (Actor *)argument;
            player_start_weapon_draw_or_stow(p, PLAYER_DROP_ITEM, 1);
            *(int *)reply = 1;
        }
        break;
    case 0x67:
        player_run_disabled = id[0];
        break;
    case 0x87: {
        PlayerCommand command;

        data->route_index = -1;
        data->carried_item = -1;
        command.state = PLAYER_CMD_SET_WEAPON;
        command.weapon_type = 0;
        player_change_state(p, &command);
        command.state = PLAYER_CMD_IDLE_HOLD;
        player_change_state(p, &command);
        break;
    }
    case MSG_KNOCKBACK:
        *fd = 0.1f;
        break;
    case MSG_FOOTSTEP:
        if (data->listener)
            actor_send_message(data->listener, &p->actor, MSG_FOOTSTEP, (int)argument, 0);
        break;
    case 0x46:
        if (p->stats) {
            data->near_range = id[3];
            data->far_range = id[4];
            ((ActorArmor *)p->stats)->near_range = data->near_range;
            ((ActorArmor *)p->stats)->far_range = data->far_range;
            if (id[5])
                p->actor.flags2 |= 0x800;
            else
                p->actor.flags2 &= 0xfffff7ff;
        }
        break;
    case 0x8a:
        player_switch_lock = id[0];
        break;
    default:
        return 0;
    case MSG_LOOK_POINT: {
        void *frame = anim_find_frame_by_id(p->actor.anim, 1001);

        if (!frame)
            return 0;
        frame_world_position(frame, (RwV3d *)argument);
        break;
    }
    case MSG_PLAYER_CONTACT:
        if (p->actor.flags2 & 0x2000000)
            id[0] = 1;
        else if (sender && ((sender->kind == KIND_CREATURE && !((Body *)sender->body)->post_cb) || sender->kind == KIND_DOOR))
            id[0] = 1;
        else
            id[0] = 0;
        break;
    }
    return 1;
}
