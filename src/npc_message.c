/* npc_message 0x132c78: a character's message handler. Messages 6 (give it an
 * item to hold), 9, 10 (a hit: damage, sparks, knock-down, death, gibs, the
 * turn on the attacker), 0x12 (delete), 0x18, 0x1c-0x1e (clips), 0x29, 0x2a,
 * 0x2b (route to a node), 0x2c, 0x2e / 0x2f (set position / matrix),
 * 0x32-0x3f (script and state commands, queries), 0x41-0x50, 0x5a / 0x5b /
 * 0x65 (step aside), 0x6b, 0x6e, 0x71, 0x73, 0x74, 0x76, 0x7a, 0x80-0x89 and
 * 0x94. Returns 1 when handled, 0 for any other message. Which messages mean
 * what is from the code; the names are the port's where it has them. The
 * jump table is at 0x3f6260 (message - 6). */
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


static RwV3d *position_of(Actor *a)
{
    return a->attach ? actor_target_position(a->attach) : &a->pos;
}

/* The actor to blame for a hit: what `sender` is attached to, else its owner, else itself. */
static Actor *blame_of(Actor *sender)
{
    Actor *owner = 0;

    if (sender->attach)
        owner = ((Attach *)sender->attach)->parent;
    if (!owner) {
        owner = sender->owner;
        if (!owner)
            owner = sender;
    }
    return owner;
}

/* Message 10, the hit. data: damage, type, joint (0: the chest). */
static void npc_hit(Actor *actor, Actor *sender, int *d)
{
    Npc *n = (Npc *)actor;
    int amount = d[0], type = d[1];
    int joint = d[2] ? d[2] : 0x3e9;
    RwV3d hit_pos;
    Actor *owner;
    int taken;

    n->last_damage_type = type;
    actor_joint_world_position(actor, joint, &hit_pos);
    owner = blame_of(sender);
    if (owner->kind == KIND_PLAYER)
        return;
    if (!(actor->flags2 & 0x40) && type == 0xd)
        return;
    if (owner->kind == KIND_NPC) {
        int k = ((Npc *)owner)->kind;

        if ((unsigned int)(k - 0xc) >= 3 && k != 0x14)
            return;
        if (type != 4)
            return;
    } else if (type != 4) {
        int k = n->kind;

        if ((unsigned int)(k - 0xc) < 3 || k == 0x14 || type == 5) {
            unsigned char colour[4];

            colour[0] = n->hit_colour >> 16;
            colour[1] = n->hit_colour >> 8;
            colour[2] = n->hit_colour;
            colour[3] = 0xff;
            impact_sparks(&hit_pos, 6, 2.0f, 0x14, 4.905f, 0, 0, 0, 0);
            impact_sparks(&hit_pos, 0xc, 0.5f, 0x28, 0.98100007f, colour, 0, 0, 1);
        } else if (effect_container) {
            effect_start(actor, effect_container->hit_effect, 0, 1, 0.3f, joint);
        }
    }

    if (n->health <= 0)
        return;
    taken = actor_take_damage(actor, sender, amount, type, 0);
    if ((unsigned int)(n->kind - 0xc) >= 3)
        n->health = n->health + taken;

    if (n->health > 0) {
        int roll = rand_int_range(0, 100);

        if (n->state != NPC_STATE_MELEE && type != 0 && (unsigned int)(roll - 0x33) < 0x1d) {
            int clip = npc_hit_clip(actor, sender);

            if (actor->anim->clip != clip)
                actor_start_clip(actor, clip, 0x12);
            n->state = NPC_STATE_HIT;
        }
        if (actor->flags2 & 0x40)
            return;
        if (actor == controlled_actor)
            return;
        if (n->weapon) {
            if (n->target == owner)
                return;
            if (owner->kind != KIND_CREATURE)
                return;
            n->target = owner;
            n->state = NPC_STATE_ENGAGE;
        } else {
            n->target = owner;
            if (n->state == NPC_STATE_KEEP_AWAY || n->state == NPC_STATE_CROUCH)
                return;
            n->state = NPC_STATE_KEEP_AWAY;
            n->stuck_timer = 0.0f;
        }
        return;
    }

    n->health = 0;
    if (type != 4 && (unsigned int)taken < (unsigned int)n->field_180) {
        /* hurt but not killed: the knock-back */
        actor_start_clip(actor, 0x6c, 0x12);
        actor->flags |= 0x1000000;
        n->state = NPC_STATE_KNOCKDOWN;
        body_use_joint_sphere(actor);
    } else {
        int count = (amount * 5) / (short)n->stats->start_health + 5;
        RwV3d attacker, at, burst;
        float far_scale = 5.0f, near_scale = 1.0f, strength, dist;

        if (count > 10)
            count = 10;
        attacker = *position_of(sender);
        if (sender->kind == KIND_AMMO) {
            float *w = (float *)(ACTOR_DATA(sender));

            if (0.0f < w[0x2c / 4])
                far_scale = w[0x2c / 4];
            if (0.0f < w[0x30 / 4])
                near_scale = w[0x30 / 4];
        }
        if (!actor_joint_world_position(actor, d[2] ? d[2] : 0x447, &at)) {
            RwV3d *p = position_of(actor);
            float h = actor->height * 0.5f;
            float *up = actor->attach ? (float *)path_point_position(actor->attach) + 4 : &actor->up.x;

            at.x = p->x + h * up[0];
            at.y = p->y + h * up[1];
            at.z = p->z + h * up[2];
        }
        burst = at;
        dist = vu0_distance(&at, &attacker);
        strength = far_scale;
        if (!(dist < near_scale) && far_scale != near_scale)
            strength = near_scale + (dist - near_scale) / (far_scale - near_scale);
        actor_spawn_gib_burst(strength, actor, &burst, count);
        if (actor == controlled_actor) {
            actor->flags |= 0x01200008;
            n->wait_arg = 0;
            n->timer = 1.5f;
            n->state_return = NPC_STATE_KNOCKDOWN;
            n->state = NPC_STATE_WAIT;
            n->wait_trigger = 0;
        }
    }
    if (actor->owner)
        actor_send_message(actor->owner, actor, 0x62, 0, 0);
    if (n->field_218) {
        if (blame_of(sender)->kind == KIND_PLAYER)
            n->state = NPC_STATE_DEAD;
    }
    npc_update(actor);
}

/* Message 0x3c, play a voice line and wait for it (NPC_STATE_TALK). */
static void npc_say(Actor *actor, int *d)
{
    Npc *n = (Npc *)actor;
    int line = d[3];
    int handle;

    cutscene_set_audio_index(line);
    handle = voice_over_play(line, 0, d[8] ? actor : 0);
    cutscene_set_current_actor((void *)handle);
    if (handle == 0) {
        n->wait_arg = 0;
        n->timer = 1.0f;
        n->wait_trigger = 0xff;
        n->state_return = n->state;
        n->state = NPC_STATE_WAIT;
        return;
    }
    if (d[7])
        voice_fx_on(handle);
    else
        voice_fx_off(handle);
    if (d[4]) {
        if (voice_lip_data(line, handle, (LipSync *)&talk_line))
            talk_line.speaker = actor;
    }
    talk_line.active = d[5];
    n->wait_arg = d[1];
    n->voice = handle;
    talk_line.volume = *(float *)&d[6];
    n->state_return = n->state;
    n->state = NPC_STATE_TALK;
}

int npc_message(Actor *actor, Actor *sender, int message, int data, void *reply)
{
    Npc *n = (Npc *)actor;
    int *d = (int *)data;
    float *fd = (float *)data;

    if (!trigger_get(n->update_trigger) && message < 0x70)
        return 1;
    if ((unsigned int)(message - 6) >= 0x8f)
        return 0;

    switch (message) {
    case 0x94:
        printf("FUCK!!!\n");
        actor_sound_stop(n->voice, 0.4f);
        actor_play_sound(0x112, actor, 0, 0.0f, 0.0f, 0);
        n->voice = -1;
        return 1;
    case 0x73:
        npc_remote_input(actor, d[0]);
        return 1;
    case MSG_HIT:
        if (n->state == NPC_STATE_CROUCH) {
            n->stuck_timer = 0.0f;
            return 1;
        }
        if (n->kind == 0x14)
            return 1;
        if (actor->flags & 2)
            return 1;
        npc_hit(actor, sender, d);
        return 1;
    case 0x2e:
        actor->pos.x = fd[0];
        actor->flags |= ACTOR_MOVED;
        actor->pos.y = fd[1];
        actor->pos.z = fd[2];
        if (ACTOR_BODY(actor)) {
            void (*fn)(void *) = *(void (**)(void *))((char *)ACTOR_BODY(actor) + 8);

            if (fn)
                fn(ACTOR_BODY(actor));
        }
        return 1;
    case 0x2f:
        actor->right = *(RwV3d *)&fd[0];
        actor->up = *(RwV3d *)&fd[4];
        actor->forward = *(RwV3d *)&fd[8];
        return 1;
    case 0x2b: {
        PathNode *goal;

        n->route_goal = data;
        debug_printf("Changing patrol id for %s to %d.\n",
                     (char *)held_frames - 0x80 + actor->anim->group * 0xc0, data);
        if (!actor_route_to_node(actor, n->route_goal))
            return 1;
        n->state = NPC_STATE_ROUTE;
        goal = ACTOR_ROUTE_GOAL(actor);
        if (goal->scale < vec3_distance(position_of(actor), &goal->pos)) {
            PathNode *node = ACTOR_ROUTE_NODE(actor);

            script_run_actions(actor, node->actions, node->action_count, 8, 0);
        } else {
            script_run_actions(actor, goal->actions, goal->action_count, 1, 0);
        }
        return 1;
    }
    case MSG_DELETE:
        actor_delete(actor);
        if (actor == controlled_actor) {
            actor_sound_stop(n->voice, 0.4f);
            n->voice = -1;
            actor_give_control(actor, 0);
        }
        return 1;
    case 0x29:
        if (actor == sender)
            return 1;
        n->target = sender;
        actor_give_control(sender, actor);
        actor->owner = (Actor *)data;
        if ((unsigned int)(n->kind - 0xc) >= 2)
            npc_take_item(actor, sender);
        return 1;
    case 0x2a:
        if (actor != controlled_actor)
            return 1;
        actor_sound_stop(n->voice, 0.4f);
        n->voice = -1;
        actor_give_control(actor, 0);
        n->state = NPC_STATE_IDLE;
        return 1;
    case 0x1c:
        n->state = d[4] ? NPC_STATE_PATH_WALK : NPC_STATE_PATH_RUN;
        n->step_radius = fd[6];
        return 1;
    case 0x1d:
    case 0x1e:
        if (message == 0x1e)
            actor_start_clip(actor, d[0], 0x42);
        else
            actor_start_clip(actor, d[0], 2);
        if (n->state != NPC_STATE_ONE_SHOT)
            n->state_return = (n->state == NPC_STATE_SCRIPT) ? NPC_STATE_IDLE : n->state;
        n->state = NPC_STATE_ONE_SHOT;
        return 1;
    case 0x35:
        n->notify = sender;
        n->state = NPC_STATE_USE_7A;
        return 1;
    case 0x36:
        n->notify = sender;
        n->state = data ? NPC_STATE_USE_7B_ALT : NPC_STATE_USE_7B;
        return 1;
    case 0x37:
        n->notify = sender;
        n->state = NPC_STATE_USE_7D;
        return 1;
    case 0x34:
        n->script = (void *)d[0];
        n->script_count = d[1];
        n->script_cursor = d[3];
        n->script_mask = d[2];
        return 1;
    case 0x38:
        n->timer = fd[4];
        if (fd[4] == 0.0f)
            n->timer = -(float)d[7];
        n->wait_arg = d[1];
        n->wait_trigger = d[3];
        n->state_return = n->state;
        n->state = NPC_STATE_WAIT;
        return 1;
    case 0x3c:
        npc_say(actor, d);
        return 1;
    case 0x6b:
        if (n->state != NPC_STATE_TALK)
            return 1;
        if (!voice_over_is_playing(n->voice))
            return 1;
        if (d[0])
            voice_fx_on(n->voice);
        else
            voice_fx_off(n->voice);
        return 1;
    case 0x82: {
        int line = d[3];
        int handle;

        cutscene_set_audio_index(line);
        handle = voice_over_play(line, 0, d[8] ? actor : 0);
        cutscene_set_current_actor((void *)handle);
        if (handle == 0)
            return 1;
        if (d[7])
            voice_fx_on(handle);
        else
            voice_fx_off(handle);
        voice_lip_data(line, handle, (LipSync *)&talk_line);
        talk_line.volume = fd[6];
        talk_line.speaker = actor;
        talk_line.active = d[5];
        return 1;
    }
    case MSG_MOVE_SPEED: {
        int state = n->state;
        int clip = actor->anim->clip;

        if ((unsigned int)(state - NPC_STATE_RUN) < 4 || clip == 0x2a) {
            *fd = 2.0f;
        } else if ((unsigned int)(state - NPC_STATE_BACK_STEP) < 9 && state != NPC_STATE_FOLLOW) {
            *fd = 1.0f;
        } else if (clip == 0x29) {
            *fd = 1.0f;
        } else {
            d[0] = 0;
        }
        return 1;
    }
    case MSG_CAN_TURN: {
        int state = n->state;
        int clip = actor->anim->clip;

        if ((unsigned int)(state - NPC_STATE_RUN) < 4 || clip == 0x2a) {
            d[0] = 0;
        } else if ((unsigned int)(state - NPC_STATE_BACK_STEP) < 9 && state != NPC_STATE_FOLLOW) {
            d[0] = 0;
        } else {
            d[0] = (clip != 0x29);
        }
        return 1;
    }
    case 0x3a:
        n->goal_node = d[0];
        return 1;
    case 0x3b:
        n->target = (Actor *)data;
        n->state = NPC_STATE_TURN_TO_TARGET;
        return 1;
    case 0x3d:
        n->move_target = *(RwV3d *)&fd[0];
        n->step_radius = fd[4];
        n->state = (fd[5] < 0.5f) ? NPC_STATE_PATH_WALK : NPC_STATE_PATH_RUN;
        return 1;
    case 0x3e:
        if (actor->flags & 0x1000001)
            return 1;
        if (actor == controlled_actor)
            return 1;
        n->move_target = *(RwV3d *)&fd[0];
        n->step_radius = fd[4];
        n->state = (fd[5] < 0.5f) ? NPC_STATE_WALK_TO_POINT : NPC_STATE_KEEP_AWAY_POINT;
        return 1;
    case 0x3f:
    case 0x40:
        if (npc_set_target(actor, (Actor *)data))
            return 1;
        n->route_goal = -1;
        npc_set_state(actor, NPC_STATE_IDLE);
        return 1;
    case MSG_LOOK_AT:
        n->variant_hold = data;
        n->step_radius = 0.0f;
        return 1;
    case MSG_CHARACTER_TICK:
        if (n->variant_hold) {
            Actor *aim = (Actor *)n->variant_hold;

            if (0.0f < n->step_radius) {
                RwV3d *mine = position_of(actor);

                if (n->step_radius < vec3_distance(mine, position_of(aim)))
                    return 1;
            }
            actor_aim_at_target(actor, aim, 0);
        }
        if (talk_line.handle == 0)
            return 1;
        if (talk_line.speaker != actor)
            return 1;
        anim_lip_sync(actor->anim, &talk_line);
        return 1;
    case 0x74:
        *fd = n->answer_74;
        return 1;
    case 0x44:
        if (data)
            n->state = NPC_STATE_SCRIPT_STEP;
        else if (n->field_22c)
            n->state = NPC_STATE_IDLE;
        n->field_22c = data;
        return 1;
    case 0x46:
        if (!n->stats)
            return 1;
        n->field_194 = d[3];
        n->field_198 = d[4];
        n->stats->near_range = d[3];
        n->stats->far_range = n->field_198;
        if (d[5])
            actor->flags2 |= 0x800;
        else
            actor->flags2 &= ~0x800;
        return 1;
    case 0x49:
        d[0] = 1;
        if (reply)
            *(int *)reply = 0;
        return 1;
    case 9:
        if (n->state == NPC_STATE_ROUTE)
            return 1;
        if (n->script)
            return 1;
        n->state = NPC_STATE_IDLE;
        return 1;
    case MSG_CHANGE_STATE:
        npc_change_state(actor, (NpcCommand *)data);
        return 1;
    case MSG_CANCEL_ACTIONS:
        n->script = 0;
        n->state = NPC_STATE_IDLE;
        return 1;
    case 0x89:
        if ((unsigned int)(n->state - NPC_STATE_WAIT) >= 2)
            return 1;
        if (n->wait_arg & 2)
            return 1;
        if (n->state == NPC_STATE_TALK)
            voice_over_stop(n->voice);
        npc_set_state(actor, n->state_return);
        n->timer = 0.0f;
        n->wait_trigger = 0;
        n->wait_arg = 0;
        return 1;
    case 0x18:
        npc_alert_flag = d[0];
        if (d[0] == 0)
            return 1;
        n->state = NPC_STATE_RELOAD;
        return 1;
    case 0x50:
        n->field_20c = d[3];
        n->field_210 = d[4];
        n->field_214 = d[5];
        return 1;
    case 0x2c: {
        int *lines = &n->field_20c;
        int line;
        int handle;

        if (n->kind == 0x14 && sender->kind == KIND_PLAYER) {
            actor_send_message(actor, sender, 0x29, 0, 0);
            return 1;
        }
        if (n->field_20c == 0 && n->field_210 == 0 && n->field_214 == 0)
            return 1;
        if (n->wait_trigger) {
            if (voice_over_is_playing(n->voice))
                return 1;
        }
        if (n->field_20c == 0) {
            do {
                line = lines[rand() % 3];
            } while (line == 0);
        } else {
            line = lines[0];
        }
        handle = voice_over_play(line, 0, 0);
        n->voice = handle;
        if (handle) {
            voice_fx_off(handle);
            voice_lip_data(line, n->voice, (LipSync *)&talk_line);
            talk_line.speaker = actor;
            talk_line.volume = 1.0f;
            talk_line.active = 0;
        }
        n->field_20c = 0;
        return 1;
    }
    case MSG_IS_FIRING:
        d[0] = (n->state == NPC_STATE_SHOOT);
        return 1;
    case MSG_IS_DOWN:
        d[0] = (n->state == NPC_STATE_DOWNED);
        return 1;
    case 0x5b:
        d[0] = 0;
        if (n->target == sender)
            d[0] = (sender->class_flags & 4) != 0;
        return 1;
    case MSG_TAKE_ITEM: {
        Actor *item = (Actor *)data;
        int joint;

        if (item && item->type == 0x117)
            joint = 2;
        else
            joint = ((unsigned int)(actor->type - 0xc) > 1) ? 0x433 : 6;
        if (!npc_hold_item(actor, item, joint))
            return 1;
        item->flags &= ~0x8;
        item->flags &= ~0x08000000;
        if (reply)
            *(int *)reply = 1;
        return 1;
    }
    case 0x41:
        n->state = NPC_STATE_IDLE;
        return 1;
    case 0x76:
        n->hold_idle = data;
        if (n->state == NPC_STATE_FOLLOW && !data)
            n->state = NPC_STATE_IDLE;
        return 1;
    case 0x80:
        if (!n->weapon)
            return 1;
        if (d[0] == n->weapon->type)
            *(int *)reply = 1;
        return 1;
    case 0x83:
        *(int *)reply = (n->last_damage_type == d[0]);
        return 1;
    case MSG_PUSHED:
        if (sender != controlled_actor)
            return 1;
        if (actor->type == 0xc || actor->type == 0x14)
            return 1;
        if (actor->flags2 & 0x2000)
            return 1;
        if (n->state != NPC_STATE_IDLE && n->state != NPC_STATE_STEP_ASIDE
            && n->state != NPC_STATE_FOLLOW) {
            if (n->state != NPC_STATE_ONE_SHOT)
                return 1;
            if (n->script)
                return 1;
            if (n->state_return != NPC_STATE_IDLE)
                return 1;
        }
        if (npc_choose_step_aside(actor, sender))
            n->state = NPC_STATE_STEP_ASIDE;
        return 1;
    case 0x86:
        if (d[3] != -1)
            n->health = d[3];
        if (d[4] != -1)
            n->field_180 = d[4];
        if (d[5] != -1)
            n->field_184 = d[5];
        if (!n->stats)
            return 1;
        n->stats->start_health = n->field_180;
        n->stats->field_02 = n->field_184;
        return 1;
    case 0x87: {
        NpcCommand cmd;

        trigger_set(n->update_trigger, 1);
        n->pending_item = -1;
        n->route_goal = -1;
        cmd.state = NPC_CMD_ITEM_UNHIDE;
        *(int *)cmd.weapon_type = 0;   /* 0: put the weapon away */
        npc_change_state(actor, &cmd);
        cmd.state = NPC_CMD_IDLE;
        npc_change_state(actor, &cmd);
        return 1;
    }
    case 0x88:
        if (n->field_20c == d[0] || n->field_210 == d[0] || n->field_214 == d[0])
            *(int *)reply = 1;
        return 1;
    case MSG_SET_LISTENER:
        n->forward_to = (Actor *)data;
        return 1;
    case MSG_FOOTSTEP:
        if (!n->forward_to)
            return 1;
        actor_send_message(n->forward_to, actor, MSG_FOOTSTEP, data, 0);
        return 1;
    case MSG_KNOCKBACK:
        *fd = 0.15f;
        return 1;
    }
    return 0;
}
