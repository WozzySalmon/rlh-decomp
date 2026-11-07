/* creature_message 0x1215d8: the creature kind's message handler (Actor.message). Dispatches on the
 * message number (7..0x93, a jump table at 0x3f5e10): hits (10), state changes from scripts (0x1a..0x4d,
 * 0x6a, 0x7d ...), voice lines and their lip sync, queries that answer through the data record or the
 * reply word, and so on. Returns 1 when handled, 0 for an unknown message (and for some queries that
 * cannot answer). Before the switch a boss model's own hook sees the message first. Written from the
 * disassembly; the roles of the messages are inferred from the port's notes. */
#include "creature.h"
#include "maths.h"
#include "camera.h"
#include "world.h"
#include "model.h"

/* Callees without a shared prototype. */
int trigger_get(int n);
void trigger_set(int n, int value);
int boss57_state_message(Creature *creature, int stage, Actor *sender, int message, void *data, void *reply);   /* 0x109678 */
int boss_message_hook(Creature *creature, int stage, Actor *sender, int message, void *data, void *reply);   /* 0x10f178 */
int boss_hit_message(Creature *creature, int stage, Actor *sender, int message, void *data, void *reply);   /* 0x10c5d0 */
void creature_ignite(float f12, Creature *creature, int a1, int a2);   /* 0x11ca18 (args from the one call) */
void creature_message_turn(Creature *creature, int direction);   /* 0x11ed38 */

Actor *actor_nearest_path_node_toward(Actor *from, Actor *to);   /* 0x196638 (returns the node) */
void creature_shake_slot_add(Creature *creature, float a, float b, float c, float d);   /* 0x115a10 */
int debug_printf(const char *format, ...);
int script_run_actions(Actor *owner, void *actions, int count, int mask, int *cursor);   /* 0x1c8ab8 */
void actor_delete(Actor *actor);
int voice_over_play(int line, int a1, Actor *owner);   /* 0x155b70: the sound handle, 0 none */
void voice_fx_on(int handle);   /* 0x160b50 */
void voice_fx_off(int handle);  /* 0x160c08 */
int voice_lip_data(int line, int handle, void *out);   /* 0x1eb518 */
int voice_over_is_playing(int handle);   /* 0x155d50 */
void voice_over_stop(int handle);   /* 0x155cd8 */
void actor_aim_at_target(Actor *actor, Actor *target, int upper);   /* 0x196ae8 */
void anim_lip_sync(AnimState *anim);   /* 0x19d4f0 */
void creature_go_to_ambush(Creature *creature, int mode);   /* 0x11a4b8 */
void weapon_lob_for_creature(float f12, float f13, float f14, Creature *creature, RwV3d *direction, int a2, int a3, int t0);   /* 0x14b888 */
int world_section_at_fn(RwV3d *point, int hint);   /* 0x1e9188 */
float atan2f(float y, float x);
float rand_float_range(float low, float high);
int rand(void);
int creature_side_hit_clip(Creature *creature, Actor *attacker);   /* 0x116218 */
int creature_light_hit_clip(Creature *creature);   /* 0x1161c8 */
int creature_is_down(Creature *creature);   /* 0x116790 */
void creature_leap_attack(Actor *creature, RwV3d *to);   /* 0x116e90 */
void *anim_find_frame_by_id(AnimState *anim, int id);   /* 0x19cf88 */
void frame_world_position(void *frame, RwV3d *out);   /* 0x1cfcb0 */
extern Actor *controlled_actor AT(0x410124);

/* Fields of the creature record past what Creature names. */
#define F(type, off) ACTOR_FIELD(self, type, off)
#define AI(c) ((AiRecord *)(c)->link)
/* The voice lip-sync record at 0x2b36c0 (creature_track): +0x10 the speaking creature, +0x14 and +0x18
 * two values copied from the message (verified use; roles open). */
#define TRACK(type, off) (*(type *)((char *)&creature_track + (off)))
/* The forward axis of an actor: from its attachment's matrix when it has one. */
#define FWD(a) ((a)->attach ? (RwV3d *)((char *)path_point_position((a)->attach) + 0x20) : &(a)->forward)
#define TARGET_POS(a) ((a)->attach ? actor_target_position((a)->attach) : &(a)->pos)

RwV3d *path_point_position(void *attach);   /* 0x192970 */

int creature_message(Actor *actor, Actor *sender, int message, void *data, void *reply)
{
    Creature *creature = (Creature *)actor;
    Actor *self = actor;
    int *id = (int *)data;
    float *fd = (float *)data;
    int *rep = (int *)reply;
    RwV3d *p;
    RwV3d v, w;
    int i, r;

    if (!trigger_get(F(int, 0x208)) || (creature->state & 0x4000000)) {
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
    case 10:
        if (creature->flags & 2)
            return 1;
        creature_on_hit(creature, sender, data);
        return 1;
    case 0x14:
        if (creature->health > 0) {
            void *node = data;

            if (creature->state != 0xd && creature->state != 0x40000001)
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
            creature->state = 0x40000002;
            creature->move_target.y = p->y;
            creature->move_target.z = p->z;
        }
        return 1;
    case 0x12:
        actor_delete(self);
        return 1;
    case 0x1a:
        creature->state = 0x80000007;
        creature->flags &= 0xffbfffff;
        return 1;
    case 0x1b:
        creature->state = 0x40000004;
        creature->flags &= 0xffbfffff;
        return 1;
    case 0x1c:
        if (id[5] == 0)
            creature->state = id[4] ? 0x40000006 : 0x8000000a;
        else
            creature->state = 0x1f;
        F(float, 0x1d0) = fd[6];
        return 1;
    case 0x1d:
    case 0x1e:
        if (message == 0x1e)
            actor_start_clip(self, id[0], 0x42);
        else
            actor_start_clip(self, id[0], 2);
        if (creature->state != 0x1a) {
            if (creature->state == 0x11)
                creature->prev_state = 0xd;
            else
                creature->prev_state = creature->state;
        }
        creature->state = 0x1a;
        if (reply && rep[4]) {
            creature_shake_slot_add(creature, ((float *)reply)[6], ((float *)reply)[7], ((float *)reply)[8], ((float *)reply)[5]);
            return 1;
        }
        return 1;
    case 0x2b:
        creature->field_18c = (int)data;
        debug_printf("Changing patrol id for %s to %d.\n", (char *)MODEL_RECORD(creature->anim->group), data);
        if (actor_route_to_node(self, creature->field_18c)) {
            RwV3d *route;

            creature->state = 0x40000001;
            p = TARGET_POS(creature);
            route = creature->route_goal;
            if (*(float *)((char *)route + 0x10) < vec3_distance(p, route)) {
                script_run_actions(self, (char *)creature->route_node + 0x30,
                                   *(int *)((char *)creature->route_node + 0x14), 8, 0);
                return 1;
            }
            route = creature->route_goal;
            script_run_actions(self, (char *)route + 0x30, *(int *)((char *)route + 0x14), 1, 0);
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
        self->body_pos.x = fd[4];
        self->body_pos.y = fd[5];
        self->body_pos.z = fd[6];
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
        creature->state = 0x1b;
        return 1;
    case 0x3c: {
        int handle;

        handle = voice_over_play(id[3], 0, id[8] ? self : 0);
        if (!handle) {
            F(int, 0x1f0) = 0;
            creature->prev_state = creature->state;
            creature->state = 0x1b;
            F(float, 0x1e8) = 1.0f;
            F(int, 0x1ec) = 255;
            return 1;
        }
        if (id[7])
            voice_fx_on(handle);
        else
            voice_fx_off(handle);
        if (id[4]) {
            if (voice_lip_data(id[3], handle, &creature_track))
                TRACK(Actor *, 0x10) = self;
        }
        TRACK(int, 0x14) = id[5];
        F(int, 0x1f0) = id[1];
        F(int, 0x204) = handle;
        TRACK(int, 0x18) = id[6];
        creature->prev_state = creature->state;
        creature->state = 0x19;
        return 1;
    }
    case 0x6b: {
        int handle;

        if (creature->state != 0x19)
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
        voice_lip_data(id[3], handle, &creature_track);
        TRACK(int, 0x18) = id[6];
        TRACK(int, 0x14) = id[5];
        return 1;
    }
    case 0x39:
        *fd = creature_alert_level(creature);
        return 1;
    case 0x3a:
        F(int, 0x1f4) = id[0];
        return 1;
    case 0x3b:
        creature->target = (Actor *)data;
        creature->state = 0x17;
        return 1;
    case 0x3d:
        creature->move_target.x = fd[0];
        creature->move_target.y = fd[1];
        creature->move_target.z = fd[2];
        F(float, 0x1d0) = fd[4];
        if (fd[5] < 0.5f)
            creature->state = 0x40000006;
        else
            creature->state = 0x8000000a;
        return 1;
    case 0x3e:
        if (creature->flags & 0x1000001)
            return 1;
        creature->move_target.x = fd[0];
        creature->move_target.y = fd[1];
        creature->move_target.z = fd[2];
        F(float, 0x1d0) = fd[4];
        if (fd[5] < 0.5f)
            creature->state = 0x40000005;
        else
            creature->state = 0x80000008;
        return 1;
    case 0x3f:
    case 0x40:
        creature_attack_target(creature, (Actor *)data);
        return 1;
    case 0x42:
        creature->watched = (Actor *)data;
        F(int, 0x1d0) = 0;
        return 1;
    case 0x43:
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
            anim_lip_sync(creature->anim);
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
    case 0x84:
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

            if (creature->state != 0xd && creature->state != 0x40000001)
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
                Actor *owner = *(Actor **)((char *)sender->attach + 0x10);

                if (owner)
                    who = owner;
            }
            creature->state = 0x16;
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
        creature->state = 0x80000008;
        v.y = p->y;
        v.z = p->z;
        creature->move_target.x = v.x;
        creature->move_target.y = v.y;
        creature->move_target.z = v.z;
        F(float, 0x1d0) = fd[0] + self->bounding_radius;
        return 1;
    case 0x32:
        F(void *, 0x1e0) = data;
        return 1;
    case 0x47:
        cts_change_actor_state(creature, (StateCommand *)data);
        return 1;
    case 0x48:
        creature->override_state = 0;
        creature->state = 0xd;
        return 1;
    case 0x89:
        r = creature->state;
        if (r != 0x19 && r != 0x1b)
            return 1;
        if (F(int, 0x1f0) & 2)
            return 1;
        if (r == 0x19)
            voice_over_stop(F(int, 0x204));
        creature_set_state(creature, creature->prev_state);
        F(int, 0x1e8) = 0;
        F(int, 0x1ec) = 0;
        F(int, 0x1f0) = 0;
        return 1;
    case 0x52:
        creature_go_to_ambush(creature, 0);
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
        creature_go_to_ambush(creature, (int)data);
        return 1;
    case 0x21: {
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
    case 0x33:
        if (F(Actor *, 0x1e0))
            actor_send_message(F(Actor *, 0x1e0), self, 0x33, (int)data, 0);
        return 1;
    case 0x5a:
        *id = creature->state == 0x8000001;
        return 1;
    case 0x5b:
        r = 0;
        if (creature->target == sender)
            r = (sender->class_flags & 3) != 0;
        *id = r;
        return 1;
    case 0x26:
        creature->field_184 = (int)data;
        creature->armor->armor = (short)(int)data;
        return 1;
    case 0x7b: {
        float up_y;

        p = TARGET_POS(creature);
        v.x = p->x;
        v.y = p->y;
        v.z = p->z;
        if (creature->attach)
            up_y = ((float *)path_point_position(creature->attach))[5];
        else
            up_y = self->body_pos.y;
        v.y = v.y + (0.0f <= up_y ? 1.0f : -1.0f);
        ACTOR_WORLD_SECTION(self) = world_section_at_fn(&v, ACTOR_WORLD_SECTION(self));
        r = camera_section(&game_camera);
        if (F(int, 0x22c) != 0 || r == -1) {
            *id = 0;
            return 1;
        }
        i = 0;
        if (ACTOR_WORLD_SECTION(self) != -1)
            i = world_sections[ACTOR_WORLD_SECTION(self)].flags & 0xa;
        if (i != 0) {
            *id = 0;
            return 1;
        }
        *id = 1;
        return 1;
    }
    case 0x36:
        F(Actor *, 0x1e4) = sender;
        creature->state = id[0] ? 0x1e : 0x1d;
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
        if (r & 0x4000000)
            return 1;
        if (r != 0x18000020) {
            if (creature->anim->clip != 0x62) {
                creature->state = 0x18000020;
                F(Actor *, 0x1e4) = sender;
                creature->prev_state = r;
                return 1;
            }
            return 1;
        }
        return 1;
    case 7:
        F(Actor *, 0x1e4) = sender;
        creature->state = 0x18000020;
        return 1;
    case 0x83:
        *rep = creature->last_hit_type == id[0];
        return 1;
    case 0x4b:
        if (creature->state != 0x8000001)
            return 1;
        creature->ai_flags |= 0x20;
        return 1;
    case 0x65:
        if (sender->kind != 7)
            return 1;
        if (creature->target != ((Creature *)sender)->target)
            return 1;
        if (creature->state != 0x13)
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
        if (creature->state == 0x38000025) {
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
        if (creature->state & 0x10000000)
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
                newstate = 0x8000026;
            } else {
                newstate = 0x8000027;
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
                    : "+m"(t));
                v.x = t[0]; v.y = t[1]; v.z = t[2];
            }
            hit_speed = 0.1f;
            F(float, 0x244) = F(float, 0x248) = (float)(data ? id[0] : 0);
            actor_send_message(sender, self, 0x7a, (int)&hit_speed, 0);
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
    case 0x75:
        if (creature->type != 0x1a)
            return 1;
        *fd = *fd * rand_float_range(0.95f, 1.0f);
        return 1;
    case 0x6a:
        if (creature->state == 0x50000007) {
            if (id[0] == -1) {
                creature->field_18c = id[0];
                creature->state = 0xd;
                return 1;
            }
            if (id[0] == creature->field_18c)
                return 1;
        } else if (creature->state == 0x18000020) {
            if (id[0] == creature->field_18c)
                return 1;
        }
        creature->field_18c = id[0];
        creature->state = 0x50000007;
        F(int, 0x258) = 0;
        return 1;
    case 0x41:
        creature->state = 0xd;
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
    case 0x71:
        *id = creature_is_down(creature);
        return 1;
    case 0x6e:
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
    case 0x7e:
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
    case 0x7f:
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
