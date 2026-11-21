/* script_run_actions 0x1c8ab8: runs a script's action list from the cursor:
 * for each action whose event mask meets `mask`, does what its id says
 * (a switch over ids 0..0x66), until the list ends, a wait action holds the
 * cursor, or an action that asks to stop is reached. Action layout:
 * script.h (id +0, mask +4, flags +8, arguments from +0xc; verified).
 * When it stops with the cursor held it saves it, or sends message 0x34
 * (the list, count, mask, cursor) to the last actor addressed. Returns that
 * actor, or 0. */
#include "actor.h"
#include "actor_kind.h"
#include "script.h"
#include "script_actions.h"
#include "sound.h"
#include "player.h"
#include "world.h"
#include "camera.h"
#include "screen.h"
#include "ingame_menu.h"
#include "journal.h"
#include "cutscene.h"
#include "input.h"
#include "chase.h"
#include "body.h"
#include "automap.h"
#include "anim.h"
#include "text.h"
#include "container.h"
#include "timer.h"
#include "gameplay.h"
#include "path.h"
#include "actor_update.h"
#include "inventory.h"
#include "save.h"
#include "door.h"
#include "actor_create.h"
#include "screenfx.h"
#include "camera_actor.h"
#include "creature.h"
#include "model.h"
#include "camera_scene.h"
#include "system.h"

/* the original reaches these gp-relative: this file's own data (OWN; scripts/own_fix.py, 2026-11-21) */
OWN(0x41059c, int save_game_flag);
OWN(0x4105a0, int script_choice_result);

/* argument n of the action as a word / as a float (the action is 30 words from +0xc; verified) */
#define PF(n) (((float *)act)[n])
/* the actor named by argument n into e0, or the action is skipped (no debug line, no stop flags) */
#define NEED_ACTOR(n) do { if (script_get_actor(act[n], &e0) != 0) goto skipped; } while (0)
#define SEND(message, data) actor_send_message(e0, 0, (message), (int)(data), 0)

/* The unit vector of *v on VU0 (lqc2, vmul, vaddy/vaddz, vrsqrt, vmulq); the
 * original inlines it (verified). */
static void unit_vector(RwV3d *v)
{
    float t[4] __attribute__((aligned(16)));

    t[0] = v->x; t[1] = v->y; t[2] = v->z; t[3] = 0.0f;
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
    v->x = t[0]; v->y = t[1]; v->z = t[2];
}

int script_run_actions(Actor *owner, void *actions, int count, int mask, int *cursor)
{
    Actor *e0;          /* the actor the current action addressed; the owner at the start of each action */
    Actor *e1;
    int idx, next, id, amask, flags, stop;
    int *act, *args;    /* the action's words; args = act + 1 (the cnd_test_* routines and some messages take it) */
    int n, v;
    int data[4];

    if (owner != 0 && ACTOR_HEALTH(owner) <= 0)
        return 0;
    e0 = 0;
    idx = 0;
    stop = 0;
    if (cursor != 0)
        idx = *cursor;
    if (idx < count) {
        for (;;) {
            act = (int *)((char *)actions + idx * SCRIPT_ACTION_SIZE);
            next = idx + 1;
            args = act + 1;
            amask = act[1];
            if ((amask & mask) == 0 || (amask & 0x20) != 0) {
                idx = next;
                goto check;
            }
            e1 = 0;
            if (amask & 0x10)
                act[1] = 0x20;
            flags = act[2];
            if (flags & 4) {
                script_skip_switch = 0;
                cinematic_input_allowed = 1;
            }
            e0 = owner;
            id = act[0];
            if ((unsigned int)id < 103) {
                switch (id) {
                case 0:
                case 1:
                case 2:
                case 4:
                    break;
                case 3:     /* label: a jump target; reached in line it does nothing... */
                    next = script_resolve_label(next, act[3], actions, count);
                    break;
                case 5:
                    NEED_ACTOR(3);
                    next = script_resolve_label(next, cnd_test_actor_attacked(e0, args), actions, count);
                    break;
                case 6:
                    next = script_resolve_label(next, cnd_test_actor_health(e0, args), actions, count);
                    break;
                case 7:
                    next = script_resolve_label(next, cnd_test_actor_state(e0, args), actions, count);
                    break;
                case 8:
                    if ((script_choice_result & act[3]) != 0)
                        next = script_resolve_label(next, act[4], actions, count);
                    else
                        next = script_resolve_label(next, act[5], actions, count);
                    break;
                case 9:
                    next = script_resolve_label(next, cnd_test_damage_type(e0, args), actions, count);
                    break;
                case 10:
                    next = script_resolve_label(next, cnd_test_inventory(args), actions, count);
                    break;
                case 11:
                    next = script_resolve_label(next, cnd_test_item_in_hand(e0, args), actions, count);
                    break;
                case 12:
                    next = script_resolve_label(next, cnd_test_triggers(args), actions, count);
                    break;
                case 13:    /* end of the list */
                    next = count;
                    break;
                case 14:
                    NEED_ACTOR(3);
                    if (act[4] == 0)
                        e0->flags2 |= 4;
                    else
                        e0->flags2 &= ~4;
                    break;
                case 15:
                    NEED_ACTOR(3);
                    if (act[4] == 0)
                        e0->flags2 &= ~0x10000;
                    else
                        e0->flags2 |= 0x10000;
                    break;
                case 16:
                    NEED_ACTOR(3);
                    if (e0->kind == KIND_PLAYER) {
                        if (act[4] == 0)
                            e0->flags2 &= ~0x2000000;
                        else
                            e0->flags2 |= 0x2000000;
                    } else {
                        if (act[4] != 0)
                            e0->flags2 &= ~0x2000;
                        else
                            e0->flags2 |= 0x2000;
                    }
                    break;
                case 17:
                    NEED_ACTOR(3);
                    if (act[4] == 0)
                        e0->flags |= 0x80000;
                    else
                        e0->flags &= ~0x80000;
                    break;
                case 18:    /* spawn act[4] items of type act[3] into the player's inventory */
                    n = act[4] - 1;
                    if (n != -1) {
                        do {
                            e0 = item_spawn(act[3]);
                            if (e0 != 0)
                                player_add_inventory_item((Player *)controlled_actor, (Weapon *)e0);
                            n--;
                        } while (n != -1);
                    }
                    break;
                case 19:
                    NEED_ACTOR(3);
                    SEND(0x50, args);
                    break;
                case 20:
                    NEED_ACTOR(3);
                    if (script_get_actor(act[4], &e1) != 0 && e1 != 0)
                        goto skipped;
                    SEND(0x40, e1);
                    break;
                case 21: {
                    float pos[3];
                    pos[0] = PF(5);
                    pos[1] = PF(6);
                    pos[2] = PF(7);
                    automap_label(act[3], act[4], (RwV3d *)pos);
                    break;
                }
                case 22:
                    if (script_get_actor(act[3], &e1) != 0)
                        goto skipped;
                    actor_send_message(e1, e0, 0x51, (int)cursor, 0);
                    break;
                case 23:
                    NEED_ACTOR(3);
                    SEND(MSG_CANCEL_ACTIONS, 0);
                    break;
                case 24:
                    NEED_ACTOR(3);
                    actor_send_message(e0, 0, 0x8b, act[4], (void *)act[5]);
                    break;
                case 25:
                    NEED_ACTOR(3);
                    *(int *)&e0->anim->rate = act[4];   /* the rate word set from an integer argument */
                    break;
                case 26:
                    NEED_ACTOR(3);
                    if (e0->body != 0) {
                        body_set_collision_param(e0, act[4] != 0);
                        if (act[5] == 0)
                            body_disable_collision(e0);
                        else
                            body_enable_collision(e0);
                    }
                    break;
                case 27:
                    NEED_ACTOR(3);
                    SEND(0x86, args);
                    break;
                case 28:
                    NEED_ACTOR(3);
                    actor_change_model(e0, act[4]);
                    if (e0->kind == KIND_PLAYER)
                        shield_effect_attach(e0, model_first_atomic(e0->anim->clump), 0x80ffa0a0, 8, 0.03f, 0.2f);
                    anim_set_clip(e0->anim, 1, 1);
                    break;
                case 29:
                    NEED_ACTOR(3);
                    SEND(0x46, args);
                    break;
                case 30:
                    if (script_skip_switch != 0 && (flags & 2) == 0)
                        goto skipped;
                    NEED_ACTOR(3);
                    SEND(MSG_CHANGE_STATE, args);
                    break;
                case 31:
                    NEED_ACTOR(3);
                    SEND(0x55, act[4]);
                    break;
                case 32:
                    script_toggle_34212c = (act[3] == 0);
                    break;
                case 33:
                    NEED_ACTOR(3);
                    SEND(0x59, &act[4]);
                    break;
                case 34:
                    NEED_ACTOR(3);
                    SEND(0x56, act[4]);
                    break;
                case 35:
                    NEED_ACTOR(3);
                    SEND(0x54, act[4]);
                    break;
                case 36:
                    NEED_ACTOR(3);
                    if (act[4] == 0)
                        actor_disable_gravity(e0);
                    else
                        actor_enable_gravity(e0);
                    break;
                case 37:
                    NEED_ACTOR(3);
                    SEND(0x2b, act[4]);
                    break;
                case 38:
                    NEED_ACTOR(3);
                    SEND(0x6b, &act[4]);
                    break;
                case 39:
                    cinematic_mode_set(act[3] == 0 ? 2 : 1);
                    pad_set_vibration_large(0, 0);
                    pad_set_vibration_small(0, 0);
                    cinematic_reset_pads();
                    break;
                case 40:
                    NEED_ACTOR(3);
                    SEND(MSG_STOP, 0);
                    break;
                case 41:
                    decal_clear_jump();
                    break;
                case 42:
                    oneshot_clear_prefetched(act[3]);
                    break;
                case 43:
                    trigger_set(act[3], 0);
                    break;
                case 44:
                    NEED_ACTOR(3);
                    SEND(MSG_DELETE, 0);
                    break;
                case 45:
                    e0 = (Actor *)inventory_find(act[3]);
                    if (e0 != 0)
                        SEND(MSG_DELETE, act[4]);
                    break;
                case 46:    /* delete every actor of kind 19 whose flag 2 (+0x1ac) is clear */
                    {
                        Actor *a = kind_lists[KIND_AMMO].first;
                        if (a == 0)
                            break;
                        while (a != 0) {
                            if ((ACTOR_FIELD(a, unsigned int, 0x1ac) & 2) == 0)
                                actor_delete(a);
                            a = a->next_of_kind;
                        }
                    }
                    break;
                case 47:
                    actor_send_message(controlled_actor, 0, 0x67, (int)&act[3], 0);
                    break;
                case 48:
                    player_set_weapon_enabled(act[3], act[4], act[5]);
                    break;
                case 49:
                    actor_send_message(controlled_actor, 0, 0x8a, (int)&act[3], 0);
                    break;
                case 50:
                    NEED_ACTOR(3);
                    if (act[4] == 0)
                        goto skipped;
                    message_box_show(inner_thought_find(act[4]), 0, 0, 0, 0);
                    break;
                case 51:
                    message_box_show(string_lookup(script_texts, act[3]), 0, 0, 0, 0);
                    break;
                case 52:
                    NEED_ACTOR(3);
                    NEED_ACTOR(4);
                    if (script_get_actor(act[5], &e1) != 0 || act[6] == 0)
                        e1 = 0;
                    SEND(0x76, e1);
                    break;
                case 53:
                    NEED_ACTOR(3);
                    if (act[4] == 0)
                        e0->field_100 |= 0x20;
                    else
                        e0->field_100 &= ~0x20;
                    break;
                case 54:    /* set bit 2n+1 of the pair array (journal_goals) */
                    v = act[3];
                    n = v >= 0 ? v : v + 15;
                    journal_goals[n >> 4] |= 1 << (v * 2 + 1);
                    break;
                case 55:
                    v = act[3];
                    n = v >= 0 ? v : v + 15;
                    journal_state_flag = 1;
                    journal_goals[n >> 4] |= 1 << ((v & 0xf) << 1);
                    break;
                case 56:
                    if (act[3] == -1) {
                        Actor *a = kind_lists[KIND_CREATURE].first;
                        if (a == 0)
                            break;
                        for (; a != 0; a = a->next_of_kind) {
                            if (a->anim == 0 || a->anim->group == 0)
                                continue;
                            if (act[4] != 0) {
                                a->flags |= 0xc;
                                a->flags2 |= 1;
                            } else if (a->flags2 & 1) {
                                a->flags &= ~0xc;
                                a->flags2 &= ~1;
                            }
                        }
                    } else {
                        Actor *t, *a;
                        if (script_get_actor(act[3], &t) != 0)
                            goto skipped;
                        if ((unsigned int)(t->kind - KIND_ACTOR_SPAWN) < 2) {
                            a = kind_lists[KIND_CREATURE].first;
                            if (a == 0)
                                break;
                            for (; a != 0; a = a->next_of_kind) {
                                if (ACTOR_FIELD(a, Actor *, 0x178) != t)
                                    continue;
                                if (act[4] != 0) {
                                    a->flags |= 0xc;
                                    a->flags2 |= 1;
                                } else if (a->flags2 & 1) {
                                    a->flags &= ~0xc;
                                    a->flags2 &= ~1;
                                }
                            }
                        } else if (act[4] != 0) {
                            t->flags |= 0xc;
                            t->flags2 |= 1;
                        } else if (t->flags2 & 1) {
                            t->flags &= ~0xc;
                            t->flags2 &= ~1;
                        }
                    }
                    break;
                case 57:
                    NEED_ACTOR(3);
                    if (e0->kind != KIND_CREATURE)
                        goto skipped;
                    SEND(0x93, args);
                    break;
                case 58:
                    e1 = owner;
                    NEED_ACTOR(3);
                    if (script_get_actor(act[4], &e1) != 0)
                        goto skipped;
                    memset(data, 0, 12);
                    data[0] = act[5];
                    data[1] = act[6];
                    data[2] = act[7];
                    actor_send_message(e0, e1, MSG_HIT, (int)data, 0);
                    break;
                case 59:
                    journal_add_email(act[4], act[3], act[5]);
                    break;
                case 60:
                    journal_state_flag = 1;
                    journal_add_entry(act[3], act[5], act[4], act[7], act[6], act[8]);
                    break;
                case 61:
                    portals_update();
                    if (act[4] != -1) {
                        WorldSection *s = &world_sections[act[4]];
                        if (s->loaded != 0) {
                            section_unload(act[4]);
                            s->flags |= 1;
                        }
                    }
                    if (act[3] == -1)
                        break;
                    if (world_sections[act[3]].loaded == 0) {
                        section_request_load(act[3]);
                        section_build(act[3], 0);
                    }
                    world_section_at(&game_camera);
                    script_load_world_section(act[3], act[4]);
                    break;
                case 62: {
                    StickFrame *stick = actor_chase_stick_frame();
                    RwMatrix m;
                    RwV3d dir, up;
                    Actor *t = actor_by_decl_index(act[3]);
                    matrix_identity(&m);
                    stick->direction.y = 0.0f;
                    dir.x = stick->direction.x;
                    dir.y = stick->direction.y;
                    dir.z = stick->direction.z;
                    up.x = 0.0f;
                    up.y = 1.0f;
                    up.z = 0.0f;
                    actor_face_direction(&m, &dir, &up);
                    t->right = m.right;
                    t->up = m.up;
                    t->forward = m.at;
                    break;
                }
                case 63:
                    actor_set_chase_stick_steering(act[3] == 0 ? 1 : 0);
                    break;
                case 64:
                    NEED_ACTOR(3);
                    SEND(0xc, args);
                    break;
                case 65:
                    motion_blur_set(PF(3), PF(4));
                    break;
                case 66:
                    NEED_ACTOR(3);
                    if (script_skip_switch == 0 || (flags & 2) != 0) {
                        actor_move_to_point(e0, (PathAction *)args);
                    } else {
                        RwV3d *point = path_point_by_index(act[4]);
                        RwMatrix *from = e0->attach != 0 ? path_point_position(e0->attach) : (RwMatrix *)&e0->right;
                        actor_set_position(e0, point, from);
                        goto skipped;
                    }
                    break;
                case 67:
                    player_set_breathing(act[3], act[4], act[5]);
                    break;
                case 68:
                    if (script_skip_switch != 0 && (flags & 2) == 0)
                        goto skipped;
                    NEED_ACTOR(3);
                    actor_play_anim(e0, act[4], 0, args);
                    break;
                case 69:
                    pad_set_vibration_large(0, 0);
                    pad_set_vibration_small(0, 0);
                    cinematic_reset_pads();
                    if (script_skip_switch != 0 && (act[2] & 2) == 0)
                        goto skipped;
                    if (file_exists(movie_names[act[3]]) == 0)
                        movie_finish_trigger(0xff);
                    else
                        movie_play(movie_names[act[3]], 1);
                    break;
                case 70:
                    oneshot_play_prefetched(act[3]);
                    break;
                case 71:
                    if (script_skip_switch != 0 && (flags & 2) == 0)
                        goto skipped;
                    NEED_ACTOR(3);
                    actor_play_sound(act[4], e0, 0, 0.0f, 0.0f, 0);
                    break;
                case 72:
                    if (cutscene_voice_blocked != 0)
                        goto skipped;
                    if (script_skip_switch != 0 && (flags & 2) == 0)
                        goto skipped;
                    NEED_ACTOR(3);
                    if (act[5] != 0) {
                        SEND(0x82, args);
                    } else {
                        int handle;
                        cutscene_set_audio_index(act[4]);
                        handle = voice_over_play(act[4], 0, act[9] != 0 ? owner : 0);
                        cutscene_set_current_actor((void *)handle);
                        if (act[8] != 0)
                            voice_fx_on(handle);
                        else
                            voice_fx_off(handle);
                    }
                    break;
                case 73:
                    if (cutscene_voice_blocked != 0)
                        goto skipped;
                    if (script_skip_switch != 0 && (flags & 2) == 0)
                        goto skipped;
                    NEED_ACTOR(3);
                    SEND(0x3c, args);
                    break;
                case 74:
                    NEED_ACTOR(3);
                    oneshot_prefetch(act[4], (int)e0, act[5]);   /* the actor address lands in the volume argument (open: probably an original quirk; the code is the checked one) */
                    break;
                case 75:
                    NEED_ACTOR(3);
                    if (e0->kind != KIND_PROP)
                        goto skipped;
                    actor_send_message(e0, 0, 0x6c, (int)&act[4], &act[5]);
                    break;
                case 76:
                    if (save_game_flag == 0)
                        checkpoint_timer = 60;
                    save_game_to_memory(game_state, 0x49);
                    checkpoint_present = 1;
                    break;
                case 77:
                    NEED_ACTOR(3);
                    SEND(act[4], 0);
                    stop = act[5];
                    break;
                case 78: {
                    Actor *t = actor_by_decl_index(act[3]);
                    int max;
                    boss_health_bar_set(t);
                    if (t == 0)
                        break;
                    actor_send_message(t, 0, MSG_SHIELD, (int)&max, 0);
                    boss_health_bar_set_max(max);
                    break;
                }
                case 79:
                    data[0] = act[4];
                    NEED_ACTOR(3);
                    SEND(0x8c, data);
                    break;
                case 80:
                    NEED_ACTOR(3);
                    SEND(MSG_START, &act[4]);
                    break;
                case 81:
                    NEED_ACTOR(3);
                    data[0] = 0;
                    if (act[4] == 0)
                        data[0] = 0x1000;
                    if (act[5] == 0)
                        data[0] |= 0x2000;
                    if (act[6] == 0)
                        data[0] |= 0x4000;
                    SEND(0x92, data);
                    break;
                case 82:
                    set_follow_distance(PF(3), PF(4), PF(5), PF(6));
                    break;
                case 83:
                    formation_set_data(act[3], act[5], PF(4));
                    break;
                case 84:
                    game_over_set(act[3], act[5], act[4]);
                    if (act[4] < 0)
                        break;
                    game_over_set_state(0, 0, 0, act[4], 255, 0, 1);
                    break;
                case 85:
                    NEED_ACTOR(3);
                    SEND(0x3a, &act[4]);
                    break;
                case 86: {
                    Actor *t = actor_by_decl_index(act[3]);
                    if (t == 0)
                        break;
                    if ((unsigned int)(t->kind - KIND_PLAYER) < 3)
                        ACTOR_FIELD(t, int, 0x1a0) = act[4];
                    break;
                }
                case 87:
                    trigger_set(act[3], 1);
                    break;
                case 88:
                    camera_set_shake_enabled(&game_camera, 1);
                    camera_shake(&game_camera, PF(4), PF(5), PF(6), PF(3));
                    break;
                case 89:
                    if (act[3] == 0) {
                        menu_wait_cinematic = 0;
                        MENU_VIEW()->page = 3;
                        screen_pop_to_game();
                    } else {
                        menu_wait_cinematic = 1;
                        MENU_VIEW()->page = 0;
                        screen_push_enter(9, 1);
                        game_sub_mode = 0;
                    }
                    break;
                case 90: {
                    float a[2], b[2];
                    a[0] = PF(5);
                    a[1] = PF(4);
                    b[0] = PF(7);
                    b[1] = PF(6);
                    static_set(act[3], a, b, act[8], PF(9));
                    break;
                }
                case 91:
                    data[0] = data[1] = data[2] = 0;
                    data[3] = 0x11;
                    NEED_ACTOR(3);
                    SEND(0x2b, -1);
                    SEND(MSG_CHANGE_STATE, data);
                    break;
                case 92:
                    if (act[3] != 0)
                        voice_over_stop(0);
                    if (act[4] != 0)
                        sound_stop_matching(0, 0, 0.0f);
                    break;
                case 93:
                    NEED_ACTOR(3);
                    if (e0->kind != KIND_CREATURE)
                        goto skipped;
                    SEND(0x6a, &act[4]);
                    break;
                case 94:
                    NEED_ACTOR(4);
                    if (script_get_actor(act[3], &e1) != 0)
                        goto skipped;
                    SEND(0x68, e1);
                    break;
                case 95:
                    if (act[12] == 0) {
                        SEND(0x44, args);
                        act[12] = 1;
                        next = idx;
                        stop = 1;
                        script_choice_result = 0;
                    } else if ((mask & 2) != 0) {
                        if (script_choice_result != 0) {
                            next = count;
                        } else {
                            SEND(0x44, 0);
                            next = script_resolve_label(next, act[11], actions, count);
                        }
                        act[12] = 0;
                    } else if (pad_pressed == 0) {
                        next = idx;
                        stop = 1;
                    } else {
                        unsigned int pad = pad_pressed;
                        int label;
                        if (pad == (unsigned int)act[3])
                            label = act[4];
                        else if (pad == (unsigned int)act[5])
                            label = act[6];
                        else if (pad == (unsigned int)act[7])
                            label = act[8];
                        else if (pad == (unsigned int)act[9])
                            label = act[10];
                        else {
                            pad_pressed = 0;
                            pad = 0;
                            label = -1;
                        }
                        next = script_resolve_label(next, label, actions, count);
                        SEND(0x44, 0);
                        script_choice_result = pad;
                    }
                    break;
                case 96:
                    player_idle_frozen = act[3];
                    break;
                case 97:
                    trigger_set(act[3], trigger_get(act[3]) == 0);
                    break;
                case 98:
                    NEED_ACTOR(3);
                    ACTOR_FIELD(e0, int, 0x2a4) = act[4];
                    ACTOR_FIELD(e0, int, 0x2ac) = act[5];
                    break;
                case 99:
                    NEED_ACTOR(3);
                    if (script_get_actor(act[4], &e1) != 0)
                        goto skipped;
                    if (script_skip_switch == 0 || (act[2] & 2) != 0) {
                        SEND(0x3b, e1);
                    } else {
                        RwV3d *to = e1->attach != 0 ? actor_target_position(e1->attach) : &e1->pos;
                        RwV3d *from = e0->attach != 0 ? actor_target_position(e0->attach) : &e0->pos;
                        RwMatrix m;
                        RwV3d d, dir;
                        d.x = to->x - from->x;
                        d.y = 0.0f;
                        d.z = to->z - from->z;
                        unit_vector(&d);
                        dir = d;
                        matrix_from_direction(&m, &dir);
                        e0->right = m.right;
                        e0->up = m.up;
                        e0->forward = m.at;
                        goto skipped;
                    }
                    break;
                case 100:
                    if (script_skip_switch != 0 && (flags & 2) == 0)
                        goto skipped;
                    NEED_ACTOR(3);
                    {
                        float f = PF(6);
                        if (f != 0.0f) {
                            screen_fade(f);
                            if (PF(5) == 0.0f)
                                PF(5) = f;
                        }
                        f = PF(7);
                        if (f != 0.0f) {
                            screen_fade(-f);
                            if (PF(5) == 0.0f)
                                PF(5) = f;
                        }
                    }
                    SEND(0x38, args);
                    break;
                case 101:
                    if ((pad_pressed & act[3]) != 0) {
                        next = script_resolve_label(next, act[4], actions, count);
                    } else {
                        next = idx;
                        stop = 1;
                    }
                    break;
                case 102:
                    pad_set_vibration_large(0, 0);
                    pad_set_vibration_small(0, 0);
                    cinematic_reset_pads();
                    movie_play("fmv/Ch7/Ch7Endin.pss", 1);
                    movie_play("fmv/Ch0/PROCRDTS.pss", 1);
                    level_requested = 0;
                    return 0;
                }
            }
            /* an action that ran: the stop flags, then the debug line */
            if (flags & 1)
                stop = 1;
            if (amask & 0x40)
                stop = 0;
            {
                int owner_model = 0, cur_model = 0;
                if (owner != 0 && owner->anim != 0)
                    owner_model = owner->anim->group;
                if (e0 != 0 && e0->anim != 0)
                    cur_model = e0->anim->group;
                debug_printf("%s sent %s to %s\n", model_records[owner_model].name, script_action_names[id],
                             model_records[cur_model].name);
                idx = next;
                if (stop != 0 && owner_model != cur_model)
                    debug_printf("ACTIONS TAKEN OVER BY %s\n", model_records[cur_model].name);
            }
            goto check;
        skipped:
            idx = next;
        check:
            if (idx >= count || stop != 0)
                break;
        }
    }
    if (stop == 0)
        return 0;
    if (cursor != 0) {
        *cursor = idx;
        if (e0 == owner)
            return (int)e0;
    }
    memset(data, 0, 16);
    data[0] = (int)actions;
    data[1] = count;
    data[2] = mask;
    data[3] = idx;
    actor_send_message(e0, 0, 0x34, (int)data, 0);
    return (int)e0;
}
