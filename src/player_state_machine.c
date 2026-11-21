/* player_state_machine 0x139e10: Nick's state machine, run each update: picks up a carried item, counts his
 * timers, runs the upper body, then does the current state (idle, talk, wait, stun, use, melee, walks, turns,
 * ladder, script); at the end plays the breath effect on its timer. */
#include "sound.h"
#include "actor_kind.h"
#include "player.h"
#include "path.h"
#include "item.h"
#include "inventory.h"
#include "actor_update.h"
#include "attach.h"
#include "rand.h"
#include "screen.h"
#include "camera_actor.h"
#include "npc.h"
#include "actor.h"

/* the original reaches these gp-relative: this file's own data (OWN; scripts/own_fix.py, 2026-11-21) */
OWN(0x40f74c, float player_stun_timer);
OWN(0x40f750, int player_down_flag);
OWN(0x40f754, float player_cooldown);
OWN(0x40f764, float player_timer_764);

#define FRAME_STEP 0.033333335f

/* Movement helpers shared with the NPCs (prototypes as in npc.h, which cannot be included here). */

void player_state_machine(Player *p)
{
    Player *player = p;
    AnimState *anim;
    float *st;
    int state;

    /* A carried item declared for the level is picked up. */
    if (p->saved_190 == -1) {
        Weapon *w = p->weapon;

        if (w != 0 && (w->actor.flags & 8) && p->actor.anim->state != UPPER_DRAW)
            w->actor.flags &= ~8;
    } else {
        Actor *a = actor_by_decl_index(p->saved_190);

        if (a == 0) {
            p->saved_190 = -1;
        } else {
            Weapon *item = player_add_inventory_item(p, (Weapon *)a);

            p->weapon = item;
            item->actor.flags &= ~8;
            p->weapon_type = item->actor.type;
            p->saved_190 = -1;
        }
    }
    if (p->armed == 0)
        player_dodge_timer = 0;
    if (0.0f <= player_cooldown)
        player_cooldown = player_cooldown - FRAME_STEP;
    if (player_timer_764 != 0.0f)
        player_timer_764 = player_timer_764 - FRAME_STEP;
    state = p->state;
    if (state != PLAYER_STUNNED) {
        player_upper_update(p);
        state = p->state;
    }
    if (state == PLAYER_ONESHOT_CLIP) {
        if (actor_clip_done(&p->actor))
            player_ladder_step(p);
    }
    anim = p->actor.anim;
    st = (float *)p->stats;

    switch (p->state) {
    case PLAYER_IDLE:
        if (p->script == 0) {
            if (talk_active == 0 || talk_voice == 0) {
                player_choose_idle_clip(p);
            } else {
                int clip = player_pick_talk_clip(p);

                if (clip != 0) {
                    if (clip == 1)
                        player_start_clip_unless_playing(p, player_pose_clip(p), 0x11);
                    else
                        actor_start_clip(&p->actor, clip, 0x12);
                    p->actor.flags &= ~0x400000;
                }
            }
        } else {
            p->state = PLAYER_SCRIPTED;
        }
        break;
    case PLAYER_WEAPON_POSE: {
        int c;

        anim = p->actor.anim;
        p->actor.flags &= ~0x400000;
        if (anim->clip != player_pose_clip(p)) {
            c = p->actor.anim->clip;
            if (c == 0x95 || c == 0x9d || c == 0x96 || c == 0x97 || c == 0x2a || c == 0x35 || c == 0x98
                || c == 0x9b || c == 0xc9 || c == 0xc8 || c == PLAYER_KICK_CLIP || c == PLAYER_RIFLE_BUTT_CLIP
                || c == 0xe8 || c == 0xe9
                || c == 0xe6 || c == 0xe7 || p->actor.anim->state == UPPER_RELOAD_PENDING)
                actor_start_clip(&p->actor, player_pose_clip(p), 0x40);
            else
                actor_start_clip(&p->actor, player_pose_clip(p), 1);
        }
        break;
    }
    case 4:
        /* what sets this state is open; the clip is the name table's ANIM_IDLE_DAZED */
        actor_start_clip(&p->actor, 0xb, 0x11);
        p->state = PLAYER_ONESHOT_CLIP;
        p->actor.flags |= 0x400000;
        break;
    case PLAYER_PICKUP_WEAPON:
        if (p->actor.anim->clip != PLAYER_PICKUP_CLIP)
            actor_start_clip(&p->actor, PLAYER_PICKUP_CLIP, 0x12);
        if (actor_clip_on_event_frame(&p->actor)) {
            actor_detach_stub(p->item);
            actor_send_message(p->item, &p->actor, MSG_TAKE_ITEM, 0, 0);
            if (p->item->kind == KIND_WEAPON)
                p->weapon = (Weapon *)p->item;
        }
        if (actor_clip_done(&p->actor))
            player_end_state(p, PLAYER_IDLE);
        break;
    case PLAYER_DROP_ITEM: {
        float zero[4];
        float forward[3], half[3], grip[3];
        RwV3d *pos;
        float *dir;

        zero[0] = 0.0f;
        zero[1] = 0.0f;
        zero[2] = 0.0f;
        if (p->actor.attach == 0) {
            pos = &p->actor.pos;
        } else {
            pos = actor_target_position(p->actor.attach);
        }
        if (p->actor.attach == 0) {
            dir = (float *)&p->actor.forward;
        } else {
            dir = (float *)((char *)path_point_position(p->actor.attach) + 0x20);
        }
        forward[0] = dir[0];
        forward[1] = dir[1];
        forward[2] = dir[2];
        half[0] = forward[0] * 0.5f;
        half[1] = forward[1] * 0.5f;
        half[2] = forward[2] * 0.5f;
        grip[2] = pos->z + half[2];
        grip[0] = pos->x + half[0];
        grip[1] = pos->y + half[1];
        player_weapon_grip_fallback((Weapon *)p->item, grip, zero);
        p->item->flags &= ~8;
        actor_send_message(p->item, &p->actor, MSG_START, 0, 0);
        p->weapon = 0;
        p->state = PLAYER_IDLE;
        break;
    }
    case 9:
        /* what sets this state is open; the port's table calls it "(scripted)" (clip 0x6c) */
        actor_start_clip(&p->actor, 0x6c, 0x12);
        p->state_return = PLAYER_IDLE;
        p->state = PLAYER_ONESHOT_CLIP;
        break;
    case PLAYER_QUICK_TURN: {
        float *s = (float *)p->stats;

        actor_play_and_turn(&p->actor, player_quick_turn_clip(p), s[4]);
        if (actor_clip_done(&p->actor))
            player_end_state(p, PLAYER_IDLE);
        break;
    }
    case PLAYER_SCRIPTED:
        player_run_pending_actions(p);
        if (p->state != PLAYER_SCRIPT_ACTIONS)
            break;
        /* fall through */
    case PLAYER_SCRIPT_ACTIONS:
        script_run_actions(&p->actor, p->script, p->script_count, p->script_flags, &p->script_cursor);
        break;
    case PLAYER_FINE_LEFT: {
        float *s = (float *)p->stats;

        actor_play_and_turn_in_place(&p->actor, player_turn_0d_clip(p), s[4]);
        break;
    }
    case PLAYER_FINE_RIGHT: {
        float *s = (float *)p->stats;

        actor_play_and_turn_in_place_reverse(&p->actor, player_turn_0e_clip(p), s[4]);
        break;
    }
    case PLAYER_TURN_TO_ACTOR: {
        Actor *t = p->target;
        RwV3d *pos = t->attach ? actor_target_position(t->attach) : &t->pos;

        if (actor_turn_toward_point(&p->actor, pos, 0))
            player_end_state(p, PLAYER_IDLE);
        player_weapon_hold(p);
        break;
    }
    case PLAYER_ONESHOT_CLIP:
        if (p->actor.anim->clip != PLAYER_LADDER_CLIP)
            break;
        if (actor_clip_frame(&p->actor) != 0x5c)
            break;
        p->ladder_timer = p->ladder_timer - 1.0f;
        if (p->ladder_timer < 1.0f) {
            p->actor.anim->playing = 0;
            player_ladder_step(p);
        }
        break;
    case PLAYER_UPPER_ONCE:
        if (p->actor.anim->clip == PLAYER_USE_MEDIUM_RIFLE_CLIP) {
            if (actor_clip_done(&p->actor))
                player_end_state(p, PLAYER_IDLE);
        } else if (p->actor.anim->state == UPPER_DRAW) {
            if (p->upper_request == 3) {
                p->upper_request = 0;
                p->weapon = 0;
            } else if (p->upper_request != 0) {
                break;
            }
            player_end_state(p, PLAYER_IDLE);
        } else {
            if (actor_upper_done(&p->actor))
                player_end_state(p, PLAYER_IDLE);
        }
        break;
    case PLAYER_WAIT: {
        int done = 0;
        float t;

        if (p->actor.anim->clip != PLAYER_LOOK_BACK_CLIP)
            player_start_clip_unless_playing(p, player_pose_clip(p), 0x11);
        if (p->wait_trigger != 0)
            done = trigger_get(p->wait_trigger) != 0;
        t = p->ladder_timer;
        if (t > 0.0f) {
            t = t - FRAME_STEP;
            done = t <= 0.0f;
            p->ladder_timer = t;
        } else if (t < 0.0f) {
            t = t + 1.0f;
            done = t >= 0.0f;
            p->ladder_timer = t;
        }
        if (done) {
            player_end_state(p, p->state_return);
            p->ladder_timer = 0.0f;
        }
        break;
    }
    case PLAYER_VOICE_WAIT:
        if (p->actor.anim->clip != PLAYER_LOOK_BACK_CLIP) {
            if (talk_voice == 0) {
                player_start_clip_unless_playing(p, player_pose_clip(p), 0x11);
            } else {
                int clip = player_pick_talk_clip(p);

                if (clip != 0) {
                    if (clip == 1)
                        player_start_clip_unless_playing(p, player_pose_clip(p), 0x11);
                    else
                        actor_start_clip(&p->actor, clip, 0x12);
                }
            }
        }
        if (voice_over_is_playing(p->voice_over) == 0)
            player_end_state(p, p->state_return);
        break;
    case PLAYER_DEAD:
        player_aim_flag_730 = 0;
        break;
    case PLAYER_HELD_POSE:
        if (p->actor.flags & 0x400000) {
            if (actor_clip_done(&p->actor) == 0)
                break;
        }
        if (p->script != 0)
            player_run_pending_actions(p);
        break;
    case PLAYER_TYPING_WAIT:
        if ((p->actor.anim->mode & 0x200) == 0)
            break;
        p->ladder_timer = p->ladder_timer - 1.0f;
        if (p->ladder_timer <= 0.0f) {
            actor_start_clip(&p->actor, PLAYER_TYPING_CLIP, 6);
            p->state = PLAYER_ONESHOT_CLIP;
        }
        break;
    case PLAYER_STUNNED:
        p->armed = 0;
        if (player_down_flag == 0) {
            actor_start_clip(&p->actor, PLAYER_STUN_CLIP, 0x11);
            player_down_flag = 1;
        } else if (player_down_flag == 1) {
            player_stun_timer = player_stun_timer - FRAME_STEP;
            if (player_stun_timer <= 0.0f) {
                actor_start_clip(&p->actor, PLAYER_GETUP_CLIP, 0x12);
                p->actor.flags |= 0x400000;
                player_down_flag = 2;
            }
        } else {
            if (player_down_flag != 2 || actor_clip_done(&p->actor) == 0)
                break;
            p->state = PLAYER_IDLE;
            player_down_flag = 0;
        }
        break;
    case PLAYER_USE_HIGH:
    case PLAYER_USE_LOW:
    case PLAYER_USE_MEDIUM:
    case PLAYER_USE_MEDIUM_ALT:
        if (p->state == PLAYER_USE_HIGH || p->state == PLAYER_USE_LOW) {
            int clip = p->state == PLAYER_USE_LOW ? PLAYER_USE_LOW_CLIP : PLAYER_USE_HIGH_CLIP;

            if (p->actor.anim->clip != clip)
                actor_start_clip(&p->actor, clip, 0x12);
        }
        if (p->item != 0 && actor_clip_on_event_frame(&p->actor))
            actor_send_message(p->item, &p->actor, MSG_START, p->state == PLAYER_USE_MEDIUM_ALT, 0);
        if (actor_clip_done(&p->actor))
            p->state = PLAYER_IDLE;
        break;
    case PLAYER_PICKUP_ITEM:
        actor_send_message(p->item, &p->actor, MSG_TAKE_ITEM, 0, 0);
        if (actor_is_weapon(p->item)) {
            player_add_inventory_item(p, (Weapon *)p->item);
        } else if (inventory_is_storable(p->item)) {
            player_add_inventory_item(p, (Weapon *)p->item);
        }
        p->state_return = PLAYER_IDLE;
        break;
    case PLAYER_MELEE: {
        /* The melee: looks for a creature within reach (PLAYER_KICK_CLIP, or PLAYER_RIFLE_BUTT_CLIP
         * when it is more than 1.0 above), then at the clip's event frame hits it (messages 0x7e, 10). */
        ActorQuery q;
        RwV3d a, b, cand, last, ca, cb;
        RwV3d *pos;
        Actor *best, *c;
        float best_d, top, d;
        int clip;

        if ((unsigned int)(p->actor.anim->clip - PLAYER_KICK_CLIP) >= 2) {
            clip = PLAYER_KICK_CLIP;
            pos = p->actor.attach ? actor_target_position(p->actor.attach) : &p->actor.pos;
            a.x = pos->x;
            a.y = pos->y;
            a.z = pos->z;
            pos = p->actor.attach ? actor_target_position(p->actor.attach) : &p->actor.pos;
            b.x = pos->x;
            b.y = pos->y;
            b.z = pos->z;
            actor_query_around(&q, &p->actor, 1.75f, 60.0f);
            best_d = 1.75f;
            best = 0;
            actor_query_set_filter(&q, 4);
            top = b.y + 10.0f;
            while ((c = actor_query_iterate(&q)) != 0) {
                pos = c->attach ? actor_target_position(c->attach) : &c->pos;
                last.x = pos->x;
                last.y = pos->y;
                last.z = pos->z;
                if (last.y + c->height < b.y)
                    continue;
                if (top < last.y)
                    continue;
                ca = b;
                cb = last;
                d = vu0_distance(&ca, &cb);
                if (d < best_d) {
                    best_d = d;
                    best = c;
                }
            }
            if (best != 0) {
                actor_send_message(best, &p->actor, MSG_AIM_POINT, (int)&last, 0);
                if (1.0f < last.y - a.y)
                    clip = PLAYER_RIFLE_BUTT_CLIP;
            }
            actor_start_clip(&p->actor, clip, 0x12);
        }
        if (actor_clip_on_event_frame(&p->actor) == 0)
            break;
        pos = p->actor.attach ? actor_target_position(p->actor.attach) : &p->actor.pos;
        a.x = pos->x;
        a.y = pos->y;
        a.z = pos->z;
        actor_query_around(&q, &p->actor, 1.75f, 60.0f);
        best_d = 1.75f;
        best = 0;
        actor_query_set_filter(&q, 0x24);
        top = a.y + 10.0f;
        while ((c = actor_query_iterate(&q)) != 0) {
            pos = c->attach ? actor_target_position(c->attach) : &c->pos;
            cand.x = pos->x;
            cand.y = pos->y;
            cand.z = pos->z;
            if (c->kind != KIND_CREATURE && c->kind != KIND_WATER)
                continue;
            if (cand.y + c->height < a.y)
                continue;
            if (top < cand.y)
                continue;
            ca = a;
            cb = cand;
            d = vu0_distance(&ca, &cb);
            if (d < best_d) {
                best_d = d;
                best = c;
            }
        }
        if (best == 0)
            break;
        actor_send_message(best, &p->actor, MSG_AIM_POINT, (int)&cand, 0);
        {
            int msg[3];

            if (best->kind == KIND_WATER) {
                msg[0] = 100;
                msg[1] = 5;
                msg[2] = 0;
                actor_send_message(best, &p->actor, MSG_HIT, (int)msg, 0);
                msg[1] = 5;
                msg[2] = 1094;
                msg[0] = 0;
                actor_send_message(&p->actor, best, MSG_HIT, (int)msg, 0);
                break;
            }
            if ((p->actor.anim->clip != PLAYER_RIFLE_BUTT_CLIP) == (1.0f < cand.y - a.y))
                break;
            msg[1] = 12;
            msg[0] = 0;
            msg[2] = 0;
            actor_send_message(best, &p->actor, MSG_HIT, (int)msg, 0);
            if (best->type == 0x19)
                break;
            msg[0] = 10;
            msg[1] = 14;
            actor_send_message(best, &p->actor, MSG_HIT, (int)msg, 0);
        }
        break;
    }
    case PLAYER_WALK_BACK:
        actor_play_and_back_step(&p->actor, player_walk_back_clip(p), st[1]);
        break;
    case PLAYER_FOLLOW_PATH:
        if (path_follow_step(&p->actor, p->saved_1f4))
            player_end_state(p, PLAYER_IDLE);
        player_weapon_hold(p);
        break;
    case PLAYER_WALK:
        actor_step_walk_clip(&p->actor, player_walk_clip(p), st[1]);
        break;
    case PLAYER_PATH_WALK:
        if (path_follow_step(&p->actor, 1))
            player_end_state(p, PLAYER_IDLE);
        break;
    case PLAYER_SIDE_STEP_LEFT:
        actor_play_and_slide(&p->actor, 0xc9, -st[2]);
        break;
    case PLAYER_SIDESTEP:
        player_sidestep(p, sidestep_direction, st[1]);
        if (collision_player_probe(p, 0.0f) == 0)
            player_end_state(p, PLAYER_IDLE);
        break;
    case PLAYER_SIDE_STEP_RIGHT:
        actor_play_and_slide(&p->actor, 0xc8, st[2]);
        break;
    case PLAYER_STICK_MOVE: {
        float mag = player_stick_magnitude();
        float rate = p->actor.anim->rate;
        float *s = (float *)p->stats;
        int walk = player_walk_clip(p);

        move_blend(&p->actor, s[1], s[2], mag * rate, walk, player_run_clip(p));
        break;
    }
    case PLAYER_MOVE_WALK:
        if (path_step_walk(&p->actor, (RwV3d *)&p->move_target, p->step_radius))
            player_end_state(p, PLAYER_IDLE);
        break;
    case PLAYER_RUN_FORWARD:
        actor_step_run_clip(&p->actor, player_run_clip(p), st[2]);
        break;
    case PLAYER_PATH_RUN:
        if (path_follow_step(&p->actor, 0))
            player_end_state(p, PLAYER_IDLE);
        break;
    case PLAYER_MOVE_RUN:
        if (path_step_run(&p->actor, (PathNode *)&p->move_target, p->step_radius))
            player_end_state(p, PLAYER_IDLE);
        break;
    case PLAYER_HIT_REACTION:
        if (actor_clip_done(&p->actor)) {
            int clip;

            if (p->state_return == PLAYER_STICK_MOVE)
                p->state_return = PLAYER_IDLE;
            clip = p->actor.anim->clip;
            if ((unsigned int)(clip - PLAYER_HIT_CLIP_FIRST) > 3) {
                player_ladder_step(p);
                break;
            }
            if (p->health > 0)
                actor_start_clip(&p->actor, clip + 4, 2);
            else
                actor_start_clip(&p->actor, clip + 8, 2);
            p->state = PLAYER_ONESHOT_CLIP;
            p->actor.flags |= 0x400000;
        }
        break;
    }

    /* The breath effect on its timer. */
    if (breath_on != 0 && breath_next == (int)update_counter) {
        RwMatrix m;
        int n;

        if (actor_joint_world_matrix(&p->actor, 3000, &m) != 0 && effect_container != 0)
            effect_start(&p->actor, effect_container->breath_effect, 0, 1, 0.0f, 3000);
        n = rand_index(breath_jitter << 1);
        breath_next = breath_next + (n - breath_jitter + breath_interval);
        if ((int)update_counter >= breath_next)
            breath_next = breath_next + 1;
    }
    (void)player;
    (void)anim;
}
