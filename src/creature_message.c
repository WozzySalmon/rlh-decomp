/* creature_message 0x1215d8: the creature kind's message handler (Actor.message). Dispatches on the
 * message number (7..0x93, a jump table at 0x3f5e10): hits (10), state changes from scripts (0x1a..0x4d,
 * 0x6a, 0x7d ...), voice lines and their lip sync, queries that answer through the data record or the
 * reply word, and so on. Returns 1 when handled, 0 for an unknown message (and for some queries that
 * cannot answer). Before the switch a boss model's own hook sees the message first. Written from the
 * disassembly; the roles of the messages are inferred from the port's notes. */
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

/* Callees without a shared prototype. */

extern Actor *controlled_actor AT(0x410124);

/* The creature record is reached through its data-block base. The named forms change the built words, so F keeps
 * the raw offsets. They name these Creature fields: +0x1b8 actions_count, +0x1bc actions_cursor,
 * +0x1c0 actions_mask, +0x1d0 field_1d0, +0x1e4 held_item, +0x1e8 field_1e8, +0x1ec hold_trigger,
 * +0x204 voice_handle, +0x208 enable_flag, +0x210 field_210, +0x214 field_214, +0x218 field_218,
 * +0x244 field_244, +0x248 field_248, +0x23c partner, +0x250 field_250, +0x258 boss_phase,
 * +0x29c route_flags. */
#define F(type, off) (*(type *)((char *)rec + (off) - 0x168))
#define AI(c) ((AiRecord *)(c)->link)
/* The voice lip-sync record at 0x2b36c0 (creature_track): +0x10 the speaking creature, +0x14 and +0x18
 * two values copied from the message (verified use; roles open). */
#define TRACK(type, off) (*(type *)((char *)&creature_track + (off)))
/* The forward axis of an actor: from its attachment's matrix when it has one. */
#define FWD(a) ((a)->attach ? &path_point_position((a)->attach)->at : &(a)->forward)
#define TARGET_POS(a) ((a)->attach ? actor_target_position((a)->attach) : &(a)->pos)


int creature_message(Actor *actor, Actor *sender, int message, void *data, void *reply)
{
    Creature *creature = (Creature *)actor;
    Actor *self = actor;
    /* The frame is 272 bytes and saves s0-s6 as the original's (0x1215d8: addiu sp,-272; sd s6,224(sp)):
     * the prologue's saved registers are the caller's, and actor_init copies the stack into an actor
     * created below this call (explosion_spawn from ammo_detonate), so they show in memory (verified:
     * the kind-19 actor's +0x4e8/+0x4f8). The original keeps actor+0x168 in s2 and a copy in s6
     * (world-section case, +0xf70); rec2 and frame_pad reproduce the register count and frame size. */
    char *rec = ACTOR_DATA(actor);
    char *rec2 = rec;
    int frame_pad[4];
    int *id = (int *)data;
    float *fd = (float *)data;
    int *rep = (int *)reply;
    RwV3d *p;
    RwV3d v, w;
    int i, r;

    __asm__("" : "=r"(rec2) : "0"(rec2));
    __asm__("" : : "r"(frame_pad) : "memory");
    if (!trigger_get(F(int, 0x208)) || (creature->state & CREATURE_STATE_DYING)) {
        if (message < 0x70)
            return 1;
    }
    if (AI(creature) && AI(creature)->word_0c == 3) {
        switch (creature->anim->group) {
        case 0x57:
            if (boss57_state_message(creature, boss_stage, sender, message, data, reply))
                return 1;
            break;
        case 0x5b:
            if (boss_message_hook(creature, boss_stage, sender, message, data, reply))
                return 1;
            break;
        case 0x5e:
            if (boss_hit_message(creature, boss_stage, sender, message, data, reply))
                return 1;
            break;
        default:
            break;
        }
    }

    switch (message) {
    case 0x93:
        if (id[3]) {
            creature_ignite(fd[5], creature, id[3], id[4]);
            return 1;
        } else {
            void *entry = 0;

            if (creature_burn_find(creature, &entry))
                creature_extinguish(entry);
            return 1;
        }
    case 0x73:
        creature_message_turn(creature, id[0]);
        return 1;
    case MSG_HIT:
        if (creature->flags & 2)
            return 1;
        creature_on_hit(creature, sender, data);
        return 1;
    case 0x14:
        if (creature->health > 0) {
            void *node = data;

            if (creature->state != CREATURE_STATE_IDLE && creature->state != CREATURE_STATE_ROUTE)
                return 1;
            if (!node) {
                node = actor_nearest_path_node_toward(sender, self);
                if (!node)
                    return 1;
            }
            creature->route_goal = (RwV3d *)node;
            F(unsigned int, 0x29c) |= 0x20000000;
            creature->route_node = actor_nearest_path_node_toward(self, sender);
            p = TARGET_POS(sender);
            creature->move_target.x = p->x;
            creature->state = CREATURE_STATE_SEARCH;
            creature->move_target.y = p->y;
            creature->move_target.z = p->z;
        }
        return 1;
    case MSG_DELETE:
        actor_delete(self);
        return 1;
    case 0x1a:
        creature->state = CREATURE_STATE_ROUTE_RUN;
        creature->flags &= 0xffbfffff;
        return 1;
    case 0x1b:
        creature->state = CREATURE_STATE_ROUTE_WALK;
        creature->flags &= 0xffbfffff;
        return 1;
    case 0x1c:
        if (id[5] == 0)
            creature->state = id[4] ? CREATURE_STATE_WALK_PATH : CREATURE_STATE_RUN_PATH;
        else
            creature->state = CREATURE_STATE_MOVE_DIRECT;
        F(float, 0x1d0) = fd[6];
        return 1;
    case 0x1d:
    case 0x1e:
        if (message == 0x1e)
            actor_start_clip(self, id[0], 0x42);
        else
            actor_start_clip(self, id[0], 2);
        if (creature->state != CREATURE_STATE_WAIT) {
            if (creature->state == CREATURE_STATE_ACTIONS)
                creature->prev_state = CREATURE_STATE_IDLE;
            else
                creature->prev_state = creature->state;
        }
        creature->state = CREATURE_STATE_WAIT;
        if (reply && rep[4]) {
            creature_shake_slot_add(creature, ((float *)reply)[6], ((float *)reply)[7], ((float *)reply)[8], ((float *)reply)[5]);
            return 1;
        }
        return 1;
    case 0x2b:
        creature->field_18c = (int)data;
        debug_printf("Changing patrol id for %s to %d.\n", model_records[creature->anim->group].name, data);
        if (actor_route_to_node(self, creature->field_18c)) {
            RwV3d *route;

            creature->state = CREATURE_STATE_ROUTE;
            p = TARGET_POS(creature);
            route = creature->route_goal;
            if (((PathNode *)route)->scale < vec3_distance(p, route)) {
                script_run_actions(self, ((PathNode *)creature->route_node)->actions,
                                   ((PathNode *)creature->route_node)->action_count, 8, 0);
                return 1;
            }
            route = creature->route_goal;
            script_run_actions(self, ((PathNode *)route)->actions, ((PathNode *)route)->action_count, 1, 0);
            return 1;
        }
        return 1;
    case 0x2e:
        creature->pos.x = fd[0];
        creature->pos.y = fd[1];
        creature->flags |= 0x2000000;
        creature->pos.z = fd[2];
        if (creature->held) {
            void (*hook)(void *) = *(void (**)(void *))((char *)creature->held + 8);

            if (hook)
                hook(creature->held);
        }
        return 1;
    case 0x2f:
        self->right.x = fd[0];
        self->right.y = fd[1];
        self->right.z = fd[2];
        self->up.x = fd[4];
        self->up.y = fd[5];
        self->up.z = fd[6];
        self->forward.x = fd[8];
        self->forward.y = fd[9];
        self->forward.z = fd[10];
        return 1;
    case 0x34:
        creature->override_state = id[0];
        F(int, 0x1b8) = id[1];
        F(int, 0x1c0) = id[2];
        F(int, 0x1bc) = id[3];
        return 1;
    case 0x38:
        F(float, 0x1e8) = fd[4];
        if (fd[4] == 0.0f)
            F(float, 0x1e8) = -(float)id[7];
        F(int, 0x1f0) = id[1];
        F(int, 0x1ec) = id[3];
        creature->prev_state = creature->state;
        creature->state = CREATURE_STATE_WAIT_TRIGGER;
        return 1;
    case 0x3c: {
        int handle;

        handle = voice_over_play(id[3], 0, id[8] ? self : 0);
        if (!handle) {
            F(int, 0x1f0) = 0;
            creature->prev_state = creature->state;
            creature->state = CREATURE_STATE_WAIT_TRIGGER;
            F(float, 0x1e8) = 1.0f;
            F(int, 0x1ec) = 255;
            return 1;
        }
        if (id[7])
            voice_fx_on(handle);
        else
            voice_fx_off(handle);
        if (id[4]) {
            if (voice_lip_data(id[3], handle, (LipSync *)&creature_track))
                creature_track.creature = (Creature *)self;
        }
        TRACK(int, 0x14) = id[5];
        F(int, 0x1f0) = id[1];
        F(int, 0x204) = handle;
        TRACK(int, 0x18) = id[6];
        creature->prev_state = creature->state;
        creature->state = CREATURE_STATE_VOICE;
        return 1;
    }
    case 0x6b: {
        int handle;

        if (creature->state != CREATURE_STATE_VOICE)
            return 1;
        handle = F(int, 0x204);
        if (voice_over_is_playing(handle)) {
            if (id[0])
                voice_fx_on(handle);
            else
                voice_fx_off(handle);
        }
        return 1;
    }
    case 0x82: {
        int handle;

        handle = voice_over_play(id[3], 0, id[8] ? self : 0);
        if (!handle)
            return 1;
        if (id[7])
            voice_fx_on(handle);
        else
            voice_fx_off(handle);
        voice_lip_data(id[3], handle, (LipSync *)&creature_track);
        TRACK(int, 0x18) = id[6];
        TRACK(int, 0x14) = id[5];
        return 1;
    }
    case MSG_MOVE_SPEED:
        *fd = creature_alert_level(creature);
        return 1;
    case 0x3a:
        F(int, 0x1f4) = id[0];
        return 1;
    case 0x3b:
        creature->target = (Actor *)data;
        creature->state = CREATURE_STATE_TURN_TO_TARGET;
        return 1;
    case 0x3d:
        creature->move_target.x = fd[0];
        creature->move_target.y = fd[1];
        creature->move_target.z = fd[2];
        F(float, 0x1d0) = fd[4];
        if (fd[5] < 0.5f)
            creature->state = CREATURE_STATE_WALK_PATH;
        else
            creature->state = CREATURE_STATE_RUN_PATH;
        return 1;
    case 0x3e:
        if (creature->flags & 0x1000001)
            return 1;
        creature->move_target.x = fd[0];
        creature->move_target.y = fd[1];
        creature->move_target.z = fd[2];
        F(float, 0x1d0) = fd[4];
        if (fd[5] < 0.5f)
            creature->state = CREATURE_STATE_WALK_TO_POINT;
        else
            creature->state = CREATURE_STATE_KEEP_AWAY;
        return 1;
    case 0x3f:
    case 0x40:
        creature_attack_target(creature, (Actor *)data);
        return 1;
    case MSG_LOOK_AT:
        creature->watched = (Actor *)data;
        F(int, 0x1d0) = 0;
        return 1;
    case MSG_CHARACTER_TICK:
        if (creature->watched) {
            if (0.0f < F(float, 0x1d0)) {
                RwV3d *a = TARGET_POS(creature);
                RwV3d *b = TARGET_POS(creature->watched);

                if (F(float, 0x1d0) < vec3_distance(a, b))
                    return 1;
            }
            actor_aim_at_target(self, creature->watched, 0);
        }
        if (creature_track.active) {
            if (creature_track.creature != creature)
                return 1;
            ((void (*)(AnimState *))anim_lip_sync)(creature->anim);   /* the original passes no line: a1 is left as it is (open) */
            return 1;
        }
        return 1;
    case 0x74:
        *fd = F(float, 0x1a4);
        return 1;
    case 0x46:
        if (creature->armor) {
            creature->field_194 = id[3];
            creature->field_198 = id[4];
            creature->armor->field_14 = id[3];
            creature->armor->field_1c = creature->field_198;
            creature->field_18c = -1;
            if (id[5])
                creature->flags2 |= 0x800;
            else
                creature->flags2 &= 0xfffff7ff;
        }
        return 1;
    case 0x49:
        r = creature->flags2 >> 9;
        goto store_flag;
    case MSG_NOT_FLAG:
        if (creature->flags2 & 0x400) {
            if (rand_int_range(0, 100) < 40) {
                *id = 0;
                return 1;
            }
        }
        r = (int)creature->flags >> 3;
    store_flag:
        *id = (r ^ 1) & 1;
        return 1;
    case 0x50:
        F(int, 0x210) = id[3];
        F(int, 0x214) = id[4];
        F(int, 0x218) = id[5];
        return 1;
    case 0x88:
        if (F(int, 0x210) != id[0] && F(int, 0x214) != id[0] && F(int, 0x218) != id[0])
            return 1;
        *rep = 1;
        return 1;
    case 0x2c: {
        int *lines = &F(int, 0x210);
        int line;

        if (lines[0] == 0 && lines[1] == 0 && lines[2] == 0)
            return 1;
        if (F(int, 0x1ec)) {
            if (voice_over_is_playing(F(int, 0x204)))
                return 1;
        }
        if (lines[0] == 0) {
            do {
                line = lines[rand() % 3];
            } while (line == 0);
        } else {
            line = lines[0];
        }
        F(int, 0x204) = voice_over_play(line, 0, 0);
        lines[0] = 0;
        return 1;
    }
    case 0x4c:
        if (trigger_get(F(int, 0x208))) {
            Actor *who;
            float reach;

            if (creature->state != CREATURE_STATE_IDLE && creature->state != CREATURE_STATE_ROUTE)
                return 1;
            p = TARGET_POS(creature);
            v.x = p->x;
            v.y = p->y;
            v.z = p->z;
            p = TARGET_POS(sender);
            w.x = p->x;
            w.y = p->y;
            w.z = p->z;
            reach = fd[0] * (float)creature->armor->field_1c / 30.0f;
            if (!(vu0_distance(&v, &w) < reach))
                return 1;
            who = sender;
            if (sender->attach) {
                Actor *owner = ((Attach *)sender->attach)->parent;

                if (owner)
                    who = owner;
            }
            creature->state = CREATURE_STATE_TURN_TO_POINT;
            p = TARGET_POS(who);
            creature->move_target.x = p->x;
            creature->move_target.y = p->y;
            creature->move_target.z = p->z;
        }
        return 1;
    case 0x4d:
        if (creature->flags & 0x4000)
            return 1;
        if (creature->health < 1)
            return 1;
        p = TARGET_POS(sender);
        v.x = p->x;
        creature->flags |= 0x8000;
        creature->state = CREATURE_STATE_KEEP_AWAY;
        v.y = p->y;
        v.z = p->z;
        creature->move_target.x = v.x;
        creature->move_target.y = v.y;
        creature->move_target.z = v.z;
        F(float, 0x1d0) = fd[0] + self->bounding_radius;
        return 1;
    case MSG_SET_LISTENER:
        F(void *, 0x1e0) = data;
        return 1;
    case MSG_CHANGE_STATE:
        cts_change_actor_state(creature, (StateCommand *)data);
        return 1;
    case MSG_CANCEL_ACTIONS:
        creature->override_state = 0;
        creature->state = CREATURE_STATE_IDLE;
        return 1;
    case 0x89:
        r = creature->state;
        if (r != CREATURE_STATE_VOICE && r != CREATURE_STATE_WAIT_TRIGGER)
            return 1;
        if (F(int, 0x1f0) & 2)
            return 1;
        if (r == CREATURE_STATE_VOICE)
            voice_over_stop(F(int, 0x204));
        creature_set_state(creature, creature->prev_state);
        F(int, 0x1e8) = 0;
        F(int, 0x1ec) = 0;
        F(int, 0x1f0) = 0;
        return 1;
    case 0x52:
        creature_go_to_ambush(creature, (Actor *)0);
        return 1;
    case 0x53:
        creature_attack_target(creature, controlled_actor);
        return 1;
    case 0x54:
        if (!data) {
            creature->link = (struct CreatureLink *)creature_ai_record(creature->type, creature->anim->group);
            creature->anim->root_scale = 1.0f;
        } else {
            if (AI(creature)->info->flags & 2)
                creature->link = (struct CreatureLink *)&creature_ai_alt_b;
            else
                creature->link = (struct CreatureLink *)&creature_ai_alt_a;
            creature->anim->root_scale = 0.0f;
        }
        return 1;
    case 0x55: {
        int *info = (int *)AI(creature)->info;

        r = info[1];
        if (r < 0)
            r = -r;
        if (!data)
            r = -r;
        info[1] = r;
        return 1;
    }
    case 0x56:
        if (data)
            creature->link = (struct CreatureLink *)&creature_ai_alt_c;
        else
            creature->link = (struct CreatureLink *)creature_ai_record(creature->type, creature->anim->group);
        return 1;
    case 0x68:
        creature_go_to_ambush(creature, (Actor *)data);
        return 1;
    case MSG_HEAL: {
        int hp = creature->health;
        int max = creature->armor->max_health;
        int msg;

        if (hp < max && hp > 0) {
            int nh = hp + (int)data;

            creature->health = nh < max ? nh : max;
            msg = 0x22;
        } else {
            msg = 0x23;
        }
        actor_send_message(sender, self, msg, 0, 0);
        return 1;
    }
    case MSG_FOOTSTEP:
        if (F(Actor *, 0x1e0))
            actor_send_message(F(Actor *, 0x1e0), self, MSG_FOOTSTEP, (int)data, 0);
        return 1;
    case MSG_IS_FIRING:
        *id = creature->state == CREATURE_STATE_MELEE;
        return 1;
    case 0x5b:
        r = 0;
        if (creature->target == sender)
            r = (sender->class_flags & 3) != 0;
        *id = r;
        return 1;
    case MSG_SET_ARMOR:
        creature->field_184 = (int)data;
        creature->armor->armor = (short)(int)data;
        return 1;
    case MSG_TICK_VETO: {
        float up_y;

        p = TARGET_POS(creature);
        v.x = p->x;
        v.y = p->y;
        v.z = p->z;
        if (creature->attach)
            up_y = ((float *)path_point_position(creature->attach))[5];
        else
            up_y = self->up.y;
        v.y = v.y + (0.0f <= up_y ? 1.0f : -1.0f);
        (*(int *)(rec2 + 4)) = world_section_at_fn(&v, (*(int *)(rec2 + 4)));
        r = camera_section(&game_camera);
        if (*(int *)(rec2 + 0xc4) != 0 || r == -1) {
            *id = 0;
            return 1;
        }
        i = 0;
        if ((*(int *)(rec2 + 4)) != -1)
            i = world_sections[(*(int *)(rec2 + 4))].flags & 0xa;
        if (i != 0) {
            *id = 0;
            return 1;
        }
        *id = 1;
        return 1;
    }
    case 0x36:
        F(Actor *, 0x1e4) = sender;
        creature->state = id[0] ? CREATURE_STATE_USE_ITEM_ALT : CREATURE_STATE_USE_ITEM;
        return 1;
    case 0x7d:
        if ((int)data == 4) {
            creature->field_17c = (int)reply;
            creature->health = (short)(unsigned short)creature->field_17c;
        }
        goto common_4f;
    case 0x4f:
    common_4f:
        r = creature->state;
        if (r & CREATURE_STATE_DYING)
            return 1;
        if (r != CREATURE_STATE_WEAPON_USE) {
            if (creature->anim->clip != 0x62) {
                creature->state = CREATURE_STATE_WEAPON_USE;
                F(Actor *, 0x1e4) = sender;
                creature->prev_state = r;
                return 1;
            }
            return 1;
        }
        return 1;
    case MSG_PICK_UP:
        F(Actor *, 0x1e4) = sender;
        creature->state = CREATURE_STATE_WEAPON_USE;
        return 1;
    case 0x83:
        *rep = creature->last_hit_type == id[0];
        return 1;
    case 0x4b:
        if (creature->state != CREATURE_STATE_MELEE)
            return 1;
        creature->ai_flags |= 0x20;
        return 1;
    case MSG_PUSHED:
        if (sender->kind != KIND_CREATURE)
            return 1;
        if (creature->target != ((Creature *)sender)->target)
            return 1;
        if (creature->state != CREATURE_STATE_ATTACK)
            return 1;
        creature->ai_flags |= 0x40;
        return 1;
    case 0x86:
        if (id[3] != -1)
            creature->health = (short)(unsigned short)id[3];
        if (id[4] != -1)
            creature->field_180 = id[4];
        if (id[5] != -1)
            creature->field_184 = id[5];
        if (!creature->armor)
            return 1;
        creature->armor->max_health = (short)(unsigned short)creature->field_180;
        creature->armor->armor = (short)(unsigned short)creature->field_184;
        return 1;
    case 0x87: {
        StateCommand cmd;

        memset(&cmd, 0, sizeof(cmd));
        trigger_set(F(int, 0x208), 1);
        F(int, 0x190) = -1;
        cmd.command = 0xf;
        creature->field_18c = -1;
        cts_change_actor_state(creature, &cmd);
        cmd.command = 0x11;
        cts_change_actor_state(creature, &cmd);
        return 1;
    }
    case 0x66:
        if (creature->state == CREATURE_STATE_SELF_DESTRUCT) {
            RwV3d *f = FWD(sender);
            RwV3d dir;

            v.x = f->x;
            v.y = f->y;
            v.z = f->z;
            dir.x = v.x * 5.0f;
            dir.y = v.y * 5.0f;
            dir.z = v.z * 5.0f;
            weapon_lob_for_creature(F(float, 0x250), 1.5f, 2.5f, creature, &dir, 20, 5, 1);
            return 1;
        }
        if (creature->state & CREATURE_STATE_UNINTERRUPTIBLE)
            return 1;
        if (AI(creature)->word_0c != 3) {
            int clip, newstate, degrees;
            unsigned int packed;
            float hit_speed, dot, angle;
            RwV3d *f;

            clip = creature_side_hit_clip(creature, sender);
            if (!clip) {
                clip = creature_light_hit_clip(creature);
                if (!clip)
                    return 1;
                newstate = CREATURE_STATE_STAGGER;
            } else {
                newstate = CREATURE_STATE_SIDE_HIT;
            }
            creature->state = newstate;
            actor_start_clip(self, clip, 0x12);
            creature->anim->upper_playing = 0;
            f = FWD(sender);
            v.x = f->x;
            v.y = f->y;
            v.z = f->z;
            v.y = 0.0f;
            w.x = v.x;
            w.y = v.y;
            w.z = v.z;
            {
                float t[4] __attribute__((aligned(16)));

                t[0] = w.x; t[1] = w.y; t[2] = w.z; t[3] = 0.0f;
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
                    : "=m"(*(Vec4f *)t) : "0"(*(Vec4f *)t));
                v.x = t[0]; v.y = t[1]; v.z = t[2];
            }
            hit_speed = 0.1f;
            F(float, 0x244) = F(float, 0x248) = (float)(data ? id[0] : 0);
            actor_send_message(sender, self, MSG_KNOCKBACK, (int)&hit_speed, 0);
            hit_speed = hit_speed * creature->armor->field_30;
            packed = (unsigned short)(int)(hit_speed * 256.0f);
            angle = atan2f(v.x, v.z);
            degrees = (short)((int)(angle * 2048.0f / 6.2831855f) + 0x600);
            {
                RwV3d *a, *b;

                a = FWD(self);
                b = FWD(sender);
                dot = a->x * b->x;
                a = FWD(self);
                b = FWD(sender);
                dot = dot + a->y * b->y;
                a = FWD(self);
                b = FWD(sender);
                dot = dot + a->z * b->z;
            }
            if (0.0f <= dot)
                degrees = (short)-degrees;
            F(int, 0x23c) = (packed << 16) + degrees;
        }
        return 1;
    case MSG_MODEL_SCALE:
        if (creature->type != 0x1a)
            return 1;
        *fd = *fd * rand_float_range(0.95f, 1.0f);
        return 1;
    case 0x6a:
        if (creature->state == CREATURE_STATE_PATROL_ATTACK) {
            if (id[0] == -1) {
                creature->field_18c = id[0];
                creature->state = CREATURE_STATE_IDLE;
                return 1;
            }
            if (id[0] == creature->field_18c)
                return 1;
        } else if (creature->state == CREATURE_STATE_WEAPON_USE) {
            if (id[0] == creature->field_18c)
                return 1;
        }
        creature->field_18c = id[0];
        creature->state = CREATURE_STATE_PATROL_ATTACK;
        F(int, 0x258) = 0;
        return 1;
    case 0x41:
        creature->state = CREATURE_STATE_IDLE;
        return 1;
    case 0x6d:
        v.x = fd[0];
        v.y = fd[1];
        v.z = fd[2];
        creature_leap_attack(self, &v);
        return 1;
    case 0x8c:
        boss_stage = id[0];
        return 1;
    case MSG_IS_DOWN:
        *id = creature_is_down(creature);
        return 1;
    case MSG_CAN_TURN:
        if (0.0f < creature_alert_level(creature)) {
            *id = 0;
            return 1;
        }
        if (creature->anim->clip == 0xa9) {
            *id = 0;
            return 1;
        }
        *id = anim_clip_lookup(0x12, creature->anim->group) ? 1 : 0;
        return 1;
    case 0x92:
        creature->ai_flags = (creature->ai_flags & 0xffff0fff) | id[0];
        return 1;
    case MSG_AIM_POINT:
        if (creature->type != 0x38) {
            if (!creature_is_down(creature))
                return 0;
            p = TARGET_POS(creature);
            fd[0] = p->x;
            fd[1] = p->y;
            fd[2] = p->z;
            fd[1] = p->y + 0.25f;
            return 1;
        }
        if (!data)
            return 1;
        goto copy_position;
    case MSG_LOOK_POINT:
        if (creature->type != 0x38) {
            void *frame = anim_find_frame_by_id(creature->anim, 1001);

            if (!frame)
                return 0;
            frame_world_position(frame, (RwV3d *)data);
            return 1;
        }
        if (!data)
            return 1;
    copy_position:
        p = TARGET_POS(creature);
        fd[0] = p->x;
        fd[1] = p->y;
        fd[2] = p->z;
        fd[1] = p->y + self->field_124;
        return 1;
    default:
        return 0;
    }
}
