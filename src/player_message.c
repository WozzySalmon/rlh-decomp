/* player_message 0x13f878: the player's message handler. A dead player (no hit points) answers only messages 0x70 and up and 0x73. Each case sets his state, fields or answers (data = the message's block, reply = where an answer goes); the cases are noted by message number. Unlisted messages return 0, handled ones 1. */
#include "player.h"
#include "attach.h"
#include "inventory.h"
#include "cutscene.h"
#include "sound.h"
#include "system.h"
#include "body.h"
#include "screen.h"

int player_aim_and_fire(Player *p, int flags);   /* 0x13e650 */
void attach_to_actor(Actor *item, Actor *parent);   /* 0x192c68 */
void actor_set_position(Actor *actor, RwV3d *position, void *matrix);   /* 0x18d120 (args inferred) */
int voice_over_play(int line, int a1, int a2);   /* 0x155b70: returns the handle (container.h's void is wrong) */
void player_empty_hook(void);   /* 0x1370d0 */
int actor_route_to_node(Actor *actor, int index);   /* 0x194000 */
float vec3_distance(RwV3d *a, RwV3d *b);   /* 0x1e1f60 */
int script_run_actions(Actor *owner, void *actions, int count, int mask, int *cursor);   /* 0x1c8ab8 */
void actor_aim_at_target(Actor *actor, Actor *target, int upper);   /* 0x196ae8 */
int voice_over_is_playing(int handle);   /* 0x155d50 */
void voice_fx_on(int handle);   /* 0x160b50 */
void anim_lip_sync(AnimState *anim, LipSync *lip);   /* 0x19d4f0 */

/* The data block (+0x168 on) is reached through its own pointer, as the original does (it keeps p + 0x168 in a register); this also gives the frame the original's layout, which the shell ejection's stack copy sees. */
#define PF(field) (*(typeof(((Player *)0)->field) *)(base + ((int)&((Player *)0)->field - 0x168)))

#define d ((int *)data)
#define f ((float *)data)
#define r ((int *)reply)

int player_message(Player *player, Actor *sender_in, int message_in, void *data_in, void *reply_in)
{
    /* The original keeps these six in s0..s5 (sender, p + 0x168, p, data, message, reply), so its frame holds them at the same slots; the shell ejection's stack copy (weapon_eject_shell -> actor_create) reads those slots (verified: the replays differ otherwise). */
    register Actor *sender asm("$16") = sender_in;
    register char *base asm("$17") = (char *)player + 0x168;
    register Player *p asm("$18") = player;
    register void *data asm("$19") = data_in;
    register int message asm("$20") = message_in;
    register void *reply asm("$21") = reply_in;
    int outgoing[4];   /* the original's frame has 16 bytes at the bottom nothing uses */

    __asm__ __volatile__("" : "+m"(outgoing));
    if (p->health <= 0 && message != 0x73 && message < 0x70)
        return 1;

    switch (message) {
    case 7:
        if (p->state != 1)
            return 1;
        PF(item) = sender;
        p->state = 0x24;
        break;
    case 9:
        if (p->state == 0x29)
            return 1;
        if (PF(script) != 0)
            return 1;
        PF(armed) = 0;
        p->state = 1;
        p->actor.anim->state = 1;
        p->actor.speed = 0.0f;
        player_aim_flag_730 = 0;
        return 1;
    case 10:
        player_on_hit(p, sender, data, reply);
        return 1;
    case 0xb:
        p->actor.anim->state = 0xb;
        break;
    case 0x10:
        if (inventory_find(sender->type)) {
            PF(item) = (Actor *)data;
            player_start_weapon_draw_or_stow(p, 7, 1);
            *r = 1;
        }
        break;
    case 0x11: {
        Actor *held = (Actor *)data;
        Actor *owner = 0;

        if (held->attach)
            owner = *(Actor **)((char *)held->attach + 0x10);
        if (sender != owner)
            return 1;
        PF(item) = held;
        p->state = 6;
        break;
    }
    case 0x15: {
        void *attach = p->actor.attach;
        Actor *carrier = 0;
        RwV3d *pos;
        RwV3d *to = (RwV3d *)data;
        float dx, dy, dz;

        if (attach && !(*(unsigned int *)attach & 4))
            carrier = *(Actor **)((char *)attach + 0x10);
        if (carrier == 0) {
            attach_to_actor(&p->actor, sender);
            return 1;
        }
        pos = attach ? actor_target_position(attach) : &p->actor.pos;
        dx = pos->x - to->x;
        dy = pos->y - to->y;
        dz = pos->z - to->z;
        if (dx * dx + dy * dy + dz * dz <= 6.25f) {
            RwV3d *matrix;

            actor_detach_stub(&p->actor);
            matrix = (RwV3d *)&p->actor.right;
            if (p->actor.attach)
                matrix = path_point_position(p->actor.attach);
            actor_set_position(&p->actor, to, matrix);
            return 1;
        }
        break;
    }
    case 0x18: {
        int index = PF(weapon_type) - WEAPON_FIRST_TYPE;
        int count = d[0];
        WeaponRow *row;

        if ((unsigned int)(sender->type - 0x120) < 2) {
            row = &weapon_rows[index];
        } else {
            int reserve = ammo_reserve[index];

            if (reserve < count)
                count = reserve;
            if (count == 0)
                return 1;
            ammo_reserve[index] = reserve - count;
            row = &weapon_rows[index];
        }
        row->pending_reload = count;
        p->actor.anim->fire_mode = 0x18;
        break;
    }
    case 0x1a:
        p->state = 0x35;
        p->actor.flags &= 0xffbfffff;
        break;
    case 0x1b:
        p->state = 0x2b;
        p->actor.flags &= 0xffbfffff;
        break;
    case 0x1c:
        p->state = d[4] != 0 ? 0x31 : 0x36;
        PF(step_radius) = f[6];
        break;
    case 0x1d:
    case 0x1e: {
        int clip = d[0];
        int state;

        if (clip == 123 && actor_is_weapon(PF(weapon)))
            clip = 124;
        if (message == 0x1e)
            actor_start_clip(&p->actor, clip, 0x42);
        else
            actor_start_clip(&p->actor, clip, 2);
        state = p->state;
        if (state != 0x10 && state != 0x12)
            p->state_return = state == 0xc ? 1 : state;
        if (clip == 124)
            p->state = 0x12;
        else
            p->state = (unsigned int)(clip - 272) > 28 ? 0x10 : 0x12;
        break;
    }
    case 0x1f:
        player_equip_weapon(p, (Weapon *)data);
        return 1;
    case 0x21: {
        int health = p->health;
        int max = PF(saved_180);

        if (health < max) {
            int now = health + (int)data;

            if (!(now < max))
                now = max;
            p->health = now;
            player_last_heal = (short)now - health;
            actor_send_message(sender, &p->actor, 0x22, 0, 0);
            return 1;
        }
        actor_send_message(sender, &p->actor, 0x23, 0, 0);
        return 1;
    }
    case 0x26:
        PF(saved_228) = (unsigned int)data;
        break;
    case 0x2b:
        PF(path_state) = (int)data;
        debug_printf("Changing patrol id for %s to %d.\n", model_records + p->actor.anim->group * 0xc0, (int)data);
        if (actor_route_to_node(&p->actor, PF(path_state))) {
            RwV3d *pos;

            p->state = 0x29;
            pos = p->actor.attach ? actor_target_position(p->actor.attach) : &p->actor.pos;
            if (((float *)p->path_node)[4] < vec3_distance(pos, (RwV3d *)p->path_node))
                script_run_actions(&p->actor, (char *)p->path_node_prev + 0x30, *(int *)((char *)p->path_node_prev + 0x14), 8, 0);
            else
                script_run_actions(&p->actor, (char *)p->path_node + 0x30, *(int *)((char *)p->path_node + 0x14), 1, 0);
            return 1;
        }
        break;
    case 0x2e: {
        Body *body;

        p->actor.pos.x = f[0];
        p->actor.flags |= ACTOR_MOVED;
        p->actor.pos.y = f[1];
        p->actor.pos.z = f[2];
        body = p->actor.body;
        if (body) {
            if (body->init_cb)
                body->init_cb(body);
        }
        return 1;
    }
    case 0x2f:
        p->actor.right.x = f[0];
        p->actor.right.y = f[1];
        p->actor.right.z = f[2];
        p->actor.body_pos.x = f[4];
        p->actor.body_pos.y = f[5];
        p->actor.body_pos.z = f[6];
        p->actor.forward.x = f[8];
        p->actor.forward.y = f[9];
        p->actor.forward.z = f[10];
        break;
    case 0x32:
        PF(listener) = (Actor *)data;
        break;
    case 0x33:
        if (PF(listener) == 0)
            break;
        actor_send_message(PF(listener), &p->actor, 0x33, (int)data, 0);
        return 1;
    case 0x34:
        PF(script) = (void *)d[0];
        PF(script_count) = d[1];
        PF(script_flags) = d[2];
        PF(script_cursor) = d[3];
        break;
    case 0x35:
    case 0x36:
    case 0x37:
        PF(item) = sender;
        if (message != 0x36) {
            player_start_weapon_draw_or_stow(p, message != 0x35 ? 0x23 : 0x20, 0);
            return 1;
        }
        actor_start_clip(&p->actor, actor_is_weapon(PF(weapon)) ? 124 : 123, 0x12);
        p->state = data != 0 ? 0x21 : 0x22;
        break;
    case 0x38:
        PF(ladder_timer) = f[4];
        if (f[4] == 0.0f)
            PF(ladder_timer) = -(float)d[7];
        PF(wait_flags) = d[1];
        PF(wait_trigger) = d[3];
        p->state_return = p->state;
        p->state = 0x13;
        break;
    case 0x39:
        f[0] = player_move_speed(p);
        break;
    case 0x3a:
        PF(saved_1f4) = d[0];
        break;
    case 0x3b:
        p->target = (Actor *)data;
        p->state = 0xf;
        break;
    case 0x3c: {
        int line = d[3];
        int handle;
        int state;

        cutscene_set_audio_index(line);
        handle = voice_over_play(line, 0, d[8] ? (int)p : 0);
        cutscene_set_current_actor((void *)handle);
        if (handle == 0) {
            PF(wait_flags) = 0;
            state = p->state;
            p->state = 0x13;
            PF(ladder_timer) = 1.0f;
            PF(wait_trigger) = 0xff;
            p->state_return = state;
            break;
        }
        if (d[7])
            voice_fx_on(handle);
        else
            voice_fx_off(handle);
        if (d[4])
            voice_lip_data(line, handle, &talk_lip);
        talk_voice = d[5];
        PF(wait_flags) = d[1];
        PF(voice_over) = handle;
        talk_scale = f[6];
        state = p->state;
        p->state = 0x14;
        p->state_return = state;
        break;
    }
    case 0x42:
        PF(follow_actor) = (Actor *)data;
        PF(step_radius) = 0.0f;
        break;
    case 0x43: {
        Actor *aim = PF(follow_actor);
        int state;

        if (PF(armed) == 0) {
            if (aim != 0 && 0.0f < PF(step_radius)) {
                RwV3d *a = p->actor.attach ? actor_target_position(p->actor.attach) : &p->actor.pos;
                RwV3d *b = aim->attach ? actor_target_position(aim->attach) : &aim->pos;

                if (PF(step_radius) < vec3_distance(a, b))
                    aim = 0;
            }
        } else {
            aim = p->target;
            if (aim == 0 || ACTOR_HEALTH(aim) <= 0) {
                p->target = 0;
                aim = player_find_lock_target(p, 0, 4, 0);
                p->target = aim;
                if (aim)
                    player_empty_hook();
            }
        }
        state = p->state;
        actor_aim_at_target(&p->actor, state != 0x10 ? aim : 0, PF(armed));
        if (talk_active) {
            anim_lip_sync(p->actor.anim, &talk_lip);
            return 1;
        }
        break;
    }
    case 0x44:
        if (data != 0)
            p->state = 0x3a;
        else if (PF(field_210) != 0)
            p->state = 1;
        PF(field_210) = (int)data;
        break;
    case 0x46: {
        ActorArmor *stats = (ActorArmor *)p->stats;

        if (stats == 0)
            return 1;
        PF(sight_near) = d[3];
        PF(sight_far) = d[4];
        stats->field_14 = d[3];
        stats->field_1c = PF(sight_far);
        if (d[5] == 0)
            p->actor.flags2 &= 0xfffff7ff;
        else
            p->actor.flags2 |= 0x800;
        break;
    }
    case 0x47:
        player_change_state(p, (PlayerCommand *)data);
        return 1;
    case 0x48:
        PF(script) = 0;
        p->state = 1;
        return 1;
    case 0x87: {
        PlayerCommand command;

        PF(saved_190) = -1;
        PF(path_state) = -1;
        command.state = 0xf;
        command.weapon_type = 0;
        player_change_state(p, &command);
        command.state = 0x11;
        player_change_state(p, &command);
        return 1;
    }
    case 0x49: {
        float tick;

        if (sender == talk_owner) {
            d[0] = 0;
            player_timer_764 = 0.1f;
            talk_owner = 0;
        } else {
            d[0] = 0;
            if (talk_owner != 0) {
                if (talk_owner->flags & 0xd || talk_owner->flags2 & 2)
                    talk_owner = 0;
                if (talk_owner != 0) {
                    int answer[4];

                    answer[0] = 0;
                    actor_send_message(talk_owner, 0, 0x7b, (int)answer, 0);
                    if (answer[0] != 0)
                        talk_owner = 0;
                    if (talk_owner != 0) {
                        talk_next = sender;
                        goto talk_done;
                    }
                }
            }
            tick = player_timer_764;
            if (tick > 0.0f) {
                if (talk_owner != 0)
                    talk_next = sender;
            } else if (talk_next == 0 || talk_next == sender) {
                d[0] = 1;
                talk_owner = sender;
                talk_next_tick = 0;
            } else if (talk_next_tick == 0) {
                talk_next_tick = update_counter;
            } else {
                int gap = talk_next_tick - update_counter;

                if (gap < 0)
                    gap = -gap;
                if (!(gap < 2))
                    talk_next = 0;
            }
        }
    talk_done:
        if (reply == 0)
            return 1;
        *r = (int)talk_owner;
        break;
    }
    case 0x4a:
        if (sender != talk_owner)
            return 1;
        talk_owner = 0;
        if (p->state == 0x1c || p->state == 0x15)
            player_timer_764 = 1.0f;
        else
            player_timer_764 = 0.1f;
        break;
    case 0x5a:
        d[0] = player_fire_flags != 0;
        break;
    case 0x5b: {
        int v = 0;

        if (p->target == sender)
            v = (sender->class_flags & 4) != 0;
        d[0] = v;
        break;
    }
    case 0x5f:
        if (ammo_reserve[sender->type - WEAPON_FIRST_TYPE] < 1) {
            d[0] = 0;
            return 1;
        }
        d[0] = 1;
        break;
    case 0x67:
        player_run_disabled = d[0];
        break;
    case 0x6b: {
        int handle;

        if (p->state != 0x14)
            return 1;
        handle = PF(voice_over);
        if (voice_over_is_playing(handle)) {
            if (d[0] == 0)
                voice_fx_off(handle);
            else
                voice_fx_on(handle);
        }
        return 1;
    }
    case 0x6e:
        d[0] = (double)player_move_speed(p) < 1.0e-6;
        break;
    case 0x71:
        d[0] = p->state == 0x1c || p->state == 0x15;
        break;
    case 0x73:
        player_aim_and_fire(p, d[0]);
        return 1;
    case 0x74:
        f[0] = PF(field_1a4);
        break;
    case 0x7a:
        f[0] = 0.1f;
        break;
    case 0x7f: {
        void *frame = anim_find_frame_by_id(p->actor.anim, 1001);

        if (frame == 0)
            return 0;
        frame_world_position(frame, (RwV3d *)data);
        return 1;
    }
    case 0x80:
        if (PF(weapon) == 0)
            return 1;
        if (PF(weapon)->actor.type == d[0])
            *r = 1;
        return 1;
    case 0x82: {
        int line = d[3];
        int handle;

        cutscene_set_audio_index(line);
        handle = voice_over_play(line, 0, d[8] ? (int)p : 0);
        cutscene_set_current_actor((void *)handle);
        if (handle == 0)
            return 1;
        if (d[7])
            voice_fx_on(handle);
        else
            voice_fx_off(handle);
        voice_lip_data(line, handle, &talk_lip);
        talk_scale = f[6];
        talk_voice = d[5];
        break;
    }
    case 0x83:
        *r = PF(last_hit_type) == d[0];
        break;
    case 0x85:
        if (!(p->actor.flags2 & ACTOR_MOVED)) {
            if (sender == 0) {
                d[0] = 0;
                return 1;
            }
            if (!((sender->kind == 7 && *(int *)((char *)sender->body + 0x10) == 0) || sender->kind == 9)) {
                d[0] = 0;
                return 1;
            }
        }
        d[0] = 1;
        break;
    case 0x86:
        if (d[3] != -1)
            p->health = d[3];
        if (d[4] != -1)
            PF(saved_180) = d[4];
        if (d[5] != -1)
            PF(saved_184) = d[5];
        if (d[6] != -1)
            PF(saved_224) = d[6];
        if (p->stats == 0)
            return 1;
        p->stats[0] = PF(saved_180);
        p->stats[1] = PF(saved_184);
        break;
    case 0x89:
        if ((unsigned int)(p->state - 0x13) >= 2)
            return 1;
        if (PF(wait_flags) & 2)
            return 1;
        if (p->state == 0x14)
            voice_over_stop(PF(voice_over));
        player_end_state(p, p->state_return);
        PF(ladder_timer) = 0.0f;
        PF(wait_trigger) = 0;
        PF(wait_flags) = 0;
        break;
    case 0x8a:
        player_switch_lock = d[0];
        break;
    case 0x8e: {
        Actor *template;
        int old, now, cap;

        if (PF(saved_228) == 0)
            return 1;
        template = item_template_find(0x14a);
        old = PF(saved_224);
        cap = ACTOR_FIELD(template, int, 0x3c);
        now = old + (int)data;
        if (!(now < cap))
            now = cap;
        player_last_ammo = old;
        PF(saved_224) = now;
        player_last_ammo = now - old;
        if (reply == 0)
            break;
        *r = now - old;
        if (PF(saved_224) == old) {
            voice_over_play(0x49d, 0, 0);
            return 1;
        }
        actor_play_sound(ACTOR_FIELD(template, int, 0x40), 0, 0, 0, 0.0f, 0.0f);
        return 1;
    }
    default:
        return 0;
    }
    return 1;
}

#undef d
#undef f
#undef r
