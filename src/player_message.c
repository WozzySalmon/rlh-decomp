/* player_message 0x13f878: the player's message handler. A dead player (no hit points) answers only messages 0x70
 * and up and 0x73. Each case sets his state, fields or answers (data = the message's block, reply = where an
 * answer goes); the cases are noted by message number. Unlisted messages return 0, handled ones 1.
 * 2026-11-20: its six register pins and an empty asm dropped by the owner's rule of 2026-11-19; match_check.py:
 * NO MATCH, 958 words differ (936 with them); swap_check.py SAME without them.
 */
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

/* the original reaches these gp-relative: this file's own data (OWN; scripts/own_fix.py, 2026-11-21) */
OWN(0x40f748, int player_fire_flags);
OWN(0x40f75c, Actor *talk_owner);
OWN(0x40f764, float player_timer_764);


/* The data block (+0x168 on) is reached through its own pointer, as the original does (it keeps p + 0x168 in a register); this also gives the frame the original's layout, which the shell ejection's stack copy sees. */
#define PF(field) (DATA_OWNER(Player, base)->field)

#define d ((int *)data)
#define f ((float *)data)
#define r ((int *)reply)

int player_message(Player *player, Actor *sender_in, int message_in, void *data_in, void *reply_in)
{
    /* The original keeps these six in s0..s5 (sender, p + 0x168, p, data, message, reply), so its frame holds them at the same slots; the shell ejection's stack copy (weapon_eject_shell -> actor_create) reads those slots (verified: the replays differ otherwise). */
    Actor *sender = sender_in;
    char *base = ACTOR_DATA(player);
    Player *p = player;
    void *data = data_in;
    int message = message_in;
    void *reply = reply_in;
    int outgoing[4];   /* the original's frame has 16 bytes at the bottom nothing uses */

    if (p->health <= 0 && message != 0x73 && message < 0x70)
        return 1;

    switch (message) {
    case MSG_PICK_UP:
        if (p->state != PLAYER_IDLE)
            return 1;
        PF(item) = sender;
        p->state = PLAYER_PICKUP_ITEM;
        break;
    case 9:
        if (p->state == PLAYER_FOLLOW_PATH)
            return 1;
        if (PF(script) != 0)
            return 1;
        PF(armed) = 0;
        p->state = PLAYER_IDLE;
        p->actor.anim->state = UPPER_HOLD;
        p->actor.speed = 0.0f;
        player_aim_flag_730 = 0;
        return 1;
    case MSG_HIT:
        player_on_hit(p, sender, data, reply);
        return 1;
    case 0xb:
        p->actor.anim->state = UPPER_FIRE;
        break;
    case 0x10:
        if (inventory_find(sender->type)) {
            PF(item) = (Actor *)data;
            player_start_weapon_draw_or_stow(p, PLAYER_DROP_ITEM, 1);
            *r = 1;
        }
        break;
    case 0x11: {
        Actor *held = (Actor *)data;
        Actor *owner = 0;

        if (held->attach)
            owner = ((Attach *)held->attach)->parent;
        if (sender != owner)
            return 1;
        PF(item) = held;
        p->state = PLAYER_PICKUP_WEAPON;
        break;
    }
    case 0x15: {
        void *attach = p->actor.attach;
        Actor *carrier = 0;
        RwV3d *pos;
        RwV3d *to = (RwV3d *)data;
        float dx, dy, dz;

        if (attach && !(((Attach *)attach)->flags & 4))
            carrier = ((Attach *)attach)->parent;
        if (carrier == 0) {
            attach_to_actor(&p->actor, sender);
            return 1;
        }
        pos = attach ? actor_target_position(attach) : &p->actor.pos;
        dx = pos->x - to->x;
        dy = pos->y - to->y;
        dz = pos->z - to->z;
        if (dx * dx + dy * dy + dz * dz <= 6.25f) {
            RwMatrix *matrix;

            actor_detach_stub(&p->actor);
            matrix = (RwMatrix *)&p->actor.right;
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
        p->state = PLAYER_PATH_RUN;
        p->actor.flags &= 0xffbfffff;
        break;
    case 0x1b:
        p->state = PLAYER_PATH_WALK;
        p->actor.flags &= 0xffbfffff;
        break;
    case 0x1c:
        p->state = d[4] != 0 ? PLAYER_MOVE_WALK : PLAYER_MOVE_RUN;
        PF(step_radius) = f[6];
        break;
    case 0x1d:
    case 0x1e: {
        int clip = d[0];
        int state;

        if (clip == PLAYER_USE_MEDIUM_CLIP && actor_is_weapon(PF(weapon)))
            clip = PLAYER_USE_MEDIUM_RIFLE_CLIP;
        if (message == 0x1e)
            actor_start_clip(&p->actor, clip, 0x42);
        else
            actor_start_clip(&p->actor, clip, 2);
        state = p->state;
        if (state != PLAYER_ONESHOT_CLIP && state != PLAYER_UPPER_ONCE)
            p->state_return = state == PLAYER_SCRIPTED ? PLAYER_IDLE : state;
        if (clip == PLAYER_USE_MEDIUM_RIFLE_CLIP)
            p->state = PLAYER_UPPER_ONCE;
        else
            p->state = (unsigned int)(clip - 272) > 28 ? PLAYER_ONESHOT_CLIP : PLAYER_UPPER_ONCE;
        break;
    }
    case 0x1f:
        player_equip_weapon(p, (Weapon *)data);
        return 1;
    case MSG_HEAL: {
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
    case MSG_SET_ARMOR:
        PF(saved_228) = (unsigned int)data;
        break;
    case 0x2b:
        PF(path_state) = (int)data;
        debug_printf("Changing patrol id for %s to %d.\n", model_records[p->actor.anim->group].name, (int)data);
        if (actor_route_to_node(&p->actor, PF(path_state))) {
            RwV3d *pos;

            p->state = PLAYER_FOLLOW_PATH;
            pos = p->actor.attach ? actor_target_position(p->actor.attach) : &p->actor.pos;
            if (((PathNode *)p->path_node)->scale < vec3_distance(pos, (RwV3d *)p->path_node))
                script_run_actions(&p->actor, ((PathNode *)p->path_node_prev)->actions,
                                   ((PathNode *)p->path_node_prev)->action_count, 8, 0);
            else
                script_run_actions(&p->actor, ((PathNode *)p->path_node)->actions,
                                   ((PathNode *)p->path_node)->action_count, 1, 0);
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
        p->actor.up.x = f[4];
        p->actor.up.y = f[5];
        p->actor.up.z = f[6];
        p->actor.forward.x = f[8];
        p->actor.forward.y = f[9];
        p->actor.forward.z = f[10];
        break;
    case MSG_SET_LISTENER:
        PF(listener) = (Actor *)data;
        break;
    case MSG_FOOTSTEP:
        if (PF(listener) == 0)
            break;
        actor_send_message(PF(listener), &p->actor, MSG_FOOTSTEP, (int)data, 0);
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
            player_start_weapon_draw_or_stow(p, message != 0x35 ? PLAYER_USE_LOW : PLAYER_USE_HIGH, 0);
            return 1;
        }
        actor_start_clip(&p->actor, actor_is_weapon(PF(weapon)) ? PLAYER_USE_MEDIUM_RIFLE_CLIP
                                                               : PLAYER_USE_MEDIUM_CLIP, 0x12);
        p->state = data != 0 ? PLAYER_USE_MEDIUM : PLAYER_USE_MEDIUM_ALT;
        break;
    case 0x38:
        PF(ladder_timer) = f[4];
        if (f[4] == 0.0f)
            PF(ladder_timer) = -(float)d[7];
        PF(wait_flags) = d[1];
        PF(wait_trigger) = d[3];
        p->state_return = p->state;
        p->state = PLAYER_WAIT;
        break;
    case MSG_MOVE_SPEED:
        f[0] = player_move_speed(p);
        break;
    case 0x3a:
        PF(saved_1f4) = d[0];
        break;
    case 0x3b:
        p->target = (Actor *)data;
        p->state = PLAYER_TURN_TO_ACTOR;
        break;
    case 0x3c: {
        int line = d[3];
        int handle;
        int state;

        cutscene_set_audio_index(line);
        handle = voice_over_play(line, 0, d[8] ? &p->actor : 0);
        cutscene_set_current_actor((void *)handle);
        if (handle == 0) {
            PF(wait_flags) = 0;
            state = p->state;
            p->state = PLAYER_WAIT;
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
        p->state = PLAYER_VOICE_WAIT;
        p->state_return = state;
        break;
    }
    case MSG_LOOK_AT:
        PF(follow_actor) = (Actor *)data;
        PF(step_radius) = 0.0f;
        break;
    case MSG_CHARACTER_TICK: {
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
        actor_aim_at_target(&p->actor, state != PLAYER_ONESHOT_CLIP ? aim : 0, PF(armed));
        if (talk_active) {
            anim_lip_sync(p->actor.anim, &talk_lip);
            return 1;
        }
        break;
    }
    case 0x44:
        if (data != 0)
            p->state = PLAYER_SCRIPT_ACTIONS;
        else if (PF(field_210) != 0)
            p->state = PLAYER_IDLE;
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
    case MSG_CHANGE_STATE:
        player_change_state(p, (PlayerCommand *)data);
        return 1;
    case MSG_CANCEL_ACTIONS:
        PF(script) = 0;
        p->state = PLAYER_IDLE;
        return 1;
    case 0x87: {
        PlayerCommand command;

        PF(saved_190) = -1;
        PF(path_state) = -1;
        command.state = PLAYER_CMD_SET_WEAPON;
        command.weapon_type = 0;
        player_change_state(p, &command);
        command.state = PLAYER_CMD_IDLE_HOLD;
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
                    actor_send_message(talk_owner, 0, MSG_TICK_VETO, (int)answer, 0);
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
        if (p->state == PLAYER_STUNNED || p->state == PLAYER_DEAD)
            player_timer_764 = 1.0f;
        else
            player_timer_764 = 0.1f;
        break;
    case MSG_IS_FIRING:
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

        if (p->state != PLAYER_VOICE_WAIT)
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
    case MSG_CAN_TURN:
        d[0] = (double)player_move_speed(p) < 1.0e-6;
        break;
    case MSG_IS_DOWN:
        d[0] = p->state == PLAYER_STUNNED || p->state == PLAYER_DEAD;
        break;
    case 0x73:
        player_aim_and_fire(p, d[0]);
        return 1;
    case 0x74:
        f[0] = PF(field_1a4);
        break;
    case MSG_KNOCKBACK:
        f[0] = 0.1f;
        break;
    case MSG_LOOK_POINT: {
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
        handle = voice_over_play(line, 0, d[8] ? &p->actor : 0);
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
    case MSG_PLAYER_CONTACT:
        if (!(p->actor.flags2 & ACTOR_MOVED)) {
            if (sender == 0) {
                d[0] = 0;
                return 1;
            }
            if (!((sender->kind == KIND_CREATURE && ((Body *)sender->body)->post_cb == 0) || sender->kind == KIND_DOOR)) {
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
        if ((unsigned int)(p->state - PLAYER_WAIT) >= 2)
            return 1;
        if (PF(wait_flags) & 2)
            return 1;
        if (p->state == PLAYER_VOICE_WAIT)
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
        actor_play_sound(ACTOR_FIELD(template, int, 0x40), 0, 0, 0.0f, 0.0f, 0);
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
