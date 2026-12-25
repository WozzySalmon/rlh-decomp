/* script_run_actions 0x1c8ab8: a near match, not in src/ (2026-12-24): 102 of its 103 actions' code is word for word the
 * original's, its start and end too. Left: action 55 (12 words; an alignment nop in 56 follows from its size).
 * What is wrong there: `journal_goals[n / 16] |= 1 << ...`. What the original's compiler saw is worked out (verified by
 * matching with it; what the programmers wrote is open): after the address and the mask came the start of a loop whose test
 * GCC could only work out late (in its global pass), then the store, then code that could have written e0 (a pointer) and
 * then an int, which was deleted as dead. Written that way action 54 matches (below); 55 comes to 3 words (its flag's store
 * and the `slt` before it stand after the load) and isn't. goal_fire.c beside this has the same; goal_list_draw's registers
 * (9 words) go wrong at the same n / 16. No text with only debug macros, prints and a debug flag gives any of them.
 * What made the rest match (verified: the words):
 *  - the action's id is a struct field, its flags have a type of their own (an enum here): this decides which loads
 *    are kept past which stores;
 *  - the mask is read through the action, the arguments through a pointer to the mask;
 *  - the cases stand in the original's order, read from its jump table;
 *  - field +0x1a0 of the actor in action 86 is a pointer; script_toggle_34212c is an array's element or a struct's field;
 *  - shield_effect_attach's arguments are worked out float, colour, float, int.
 *
 * Runs a script's action list from the cursor: for each action whose event mask meets `mask`, does what its id says
 * (a switch over ids 0..0x66), until the list ends, a wait action holds the
 * cursor, or an action that asks to stop is reached. Action layout:
 * script.h (id +0, mask +4, flags +8, arguments from +0xc; verified).
 * When it stops with the cursor held it saves it, or sends message 0x34
 * (the list, count, mask, cursor) to the last actor addressed. Returns that
 * actor, or 0. */
#define BUILT_AS_CXX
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
#include "maths.h"

/* the original reaches these gp-relative: this file's own data (OWN; scripts/own_fix.py, 2026-11-21) */
OWN(0x41059c, int save_game_flag);
OWN(0x4105a0, int script_choice_result);

/* argument n of the action (words from +4, the mask, on) as a float */
#define PF(n) (((float *)args)[(n) - 1])
/* the actor named by argument n into e0, or the action is skipped (no debug line, no stop flags) */
#define NEED_ACTOR(n) if (script_get_actor(args[(n) - 1], &e0) != 0) continue
#define SEND(message, data) actor_send_message(e0, 0, (message), (int)(data), 0)

typedef enum ScriptFlags { SCRIPT_FLAGS_0, SCRIPT_FLAGS_MAX = 100000 } ScriptFlags;
#define ACTION_FLAGS (*(ScriptFlags *)&args[1])
#define ACTION_ID (((ScriptAction *)act)->id)

extern int toggle_abs[] __asm__("script_toggle_34212c");
/* the order the arguments are worked out in: a float, the colour, a float, the int (the header has the floats last) */
typedef void (*ShieldAttachFn)(Actor *, void *, float, unsigned int, float, int);

typedef struct ScriptHit { int a, b, c; } ScriptHit;
typedef struct ScriptPoint { float x, y; } ScriptPoint;

static __inline__ void copy_vec(RwV3d *out, RwV3d *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void set_rows(Actor *a, RwMatrix *m)
{
    copy_vec(&a->right, &m->right);
    copy_vec(&a->up, &m->up);
    copy_vec(&a->forward, &m->at);
}

static __inline__ void set_vec(RwV3d *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

int script_run_actions(Actor *owner, void *actions, int count, int mask, int *cursor)
{
    Actor *e0;          /* the actor the current action addressed; the owner at the start of each action */
    Actor *e1;
    int idx, stop;

    if (owner != 0 && ACTOR_HEALTH(owner) <= 0)
        return 0;
    idx = 0;
    e0 = 0;
    stop = 0;
    if (cursor != 0)
        idx = *cursor;
    while (idx < count && stop == 0) {
        int *act = (int *)&((ScriptAction *)actions)[idx];
        int *args = act + 1;       /* the mask, the flags, then the arguments from args[2] on */
        int amask = act[1];
        int flags;

        idx++;
        if ((amask & mask) == 0 || (amask & 0x20) != 0)
            continue;
        e1 = 0;
        if (amask & 0x10)
            act[1] = 0x20;
        flags = ACTION_FLAGS;
        if (flags & 4) {
            script_skip_switch = 0;
            cinematic_input_allowed = 1;
        }
        e0 = owner;
        switch (ACTION_ID) {
        case 14:
            NEED_ACTOR(3);
            if (args[3] != 0)
                e0->flags2 &= ~4;
            else
                e0->flags2 |= 4;
            break;
        case 17:
            NEED_ACTOR(3);
            if (args[3] != 0)
                e0->flags &= ~0x80000;
            else
                e0->flags |= 0x80000;
            break;
        case 16:
            NEED_ACTOR(3);
            if (e0->kind == KIND_PLAYER) {
                if (args[3] != 0)
                    e0->flags2 |= 0x2000000;
                else
                    e0->flags2 &= ~0x2000000;
            } else {
                if (args[3] != 0)
                    e0->flags2 &= ~0x2000;
                else
                    e0->flags2 |= 0x2000;
            }
            break;
        case 15:
            NEED_ACTOR(3);
            if (args[3] != 0)
                e0->flags2 |= 0x10000;
            else
                e0->flags2 &= ~0x10000;
            break;
        case 92:
            if (args[2] != 0)
                voice_over_stop(0);
            if (args[3] != 0)
                sound_stop_matching(0, args[3], 0.0f);
            break;
        case 91: {
            int data[4];

            data[3] = 0x11;
            NEED_ACTOR(3);
            {
                unsigned int all = 0xffffffff;

                actor_send_message(e0, 0, 0x2b, all, 0);
            }
            SEND(MSG_CHANGE_STATE, data);
            break;
        }
        case 68:
            if (script_skip_switch != 0 && (flags & 2) == 0)
                continue;
            NEED_ACTOR(3);
            actor_play_anim(e0, args[3], 0, args);
            break;
        case 71:
            if (script_skip_switch != 0 && (flags & 2) == 0)
                continue;
            NEED_ACTOR(3);
            actor_play_sound(args[3], e0, 0, 0.0f, 0.0f, 0);
            break;
        case 72:
            if (cutscene_voice_blocked != 0)
                continue;
            if (script_skip_switch != 0 && (flags & 2) == 0)
                continue;
            NEED_ACTOR(3);
            if (args[4] != 0) {
                SEND(0x82, args);
            } else {
                int n = args[3];

                cutscene_set_audio_index(n);
                n = voice_over_play(n, 0, args[8] != 0 ? owner : 0);
                cutscene_set_current_actor((void *)n);
                if (args[7] != 0)
                    voice_fx_on(n);
                else
                    voice_fx_off(n);
            }
            break;
        case 100:
            if (script_skip_switch != 0 && (flags & 2) == 0)
                continue;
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
            {
                int pressed = pad_ports[0].pressed;

                if (args != 0 && (pressed & args[2]) != 0) {
                    idx = script_resolve_label(idx, args[3], (ScriptAction *)actions, count);
                } else {
                    idx--;
                    stop = 1;
                }
            }
            break;
        case 87:
            trigger_set(args[2], 1);
            break;
        case 43:
            trigger_set(args[2], 0);
            break;
        case 97:
            trigger_set(args[2], trigger_get(args[2]) == 0);
            break;
        case 80:
            NEED_ACTOR(3);
            SEND(MSG_START, &args[3]);
            break;
        case 40:
            NEED_ACTOR(3);
            SEND(MSG_STOP, 0);
            break;
        case 39:
            cinematic_mode_set(args[2] != 0 ? 1 : 2);
            pad_set_vibration_large(0, 0);
            pad_set_vibration_small(0, 0);
            cinematic_reset_pads();
            break;
        case 85:
            NEED_ACTOR(3);
            SEND(0x3a, &args[3]);
            break;
        case 99:
            NEED_ACTOR(3);
            if (script_get_actor(args[3], &e1) != 0)
                continue;
            if (script_skip_switch != 0 && (ACTION_FLAGS & 2) == 0) {
                RwV3d *to = e1->attach != 0 ? actor_target_position(e1->attach) : &e1->pos;
                RwV3d *from = e0->attach != 0 ? actor_target_position(e0->attach) : &e0->pos;
                RwV3d d;

                set_vec(&d, to->x - from->x, 0.0f, to->z - from->z);
                vec3_normalize_inline(&d);
                RwMatrix m;
                matrix_from_direction(&m, &d);
                set_rows(e0, &m);
                continue;
            }
            SEND(0x3b, e1);
            break;
        case 37:
            NEED_ACTOR(3);
            SEND(0x2b, args[3]);
            break;
        case 38:
            NEED_ACTOR(3);
            SEND(0x6b, &args[3]);
            break;
        case 73:
            if (cutscene_voice_blocked != 0)
                continue;
            if (script_skip_switch != 0 && (flags & 2) == 0)
                continue;
            NEED_ACTOR(3);
            SEND(0x3c, args);
            break;
        case 95:
            if (args[11] == 0) {
                SEND(0x44, args);
                idx--;
                args[11] = 1;
                stop = 1;
                script_choice_result = 0;
            } else if ((mask & 2) != 0) {
                if (script_choice_result == 0) {
                    SEND(0x44, 0);
                    idx = script_resolve_label(idx, args[10], (ScriptAction *)actions, count);
                } else {
                    idx = count;
                }
                args[11] = 0;
            } else {
                PadPort *port = &pad_ports[0];
                int pad = port->pressed;
                unsigned int label;

                if (args != 0 && pad != 0) {
                    if (pad == args[2]) {
                        label = args[3];
                    } else if (pad == args[4]) {
                        label = args[5];
                    } else if (pad == args[6]) {
                        label = args[7];
                    } else if (pad == args[8]) {
                        label = args[9];
                    } else {
                        port->pressed = 0;
                        pad = 0;
                        label = 0xffffffff;
                    }
                    idx = script_resolve_label(idx, label, (ScriptAction *)actions, count);
                    SEND(0x44, 0);
                    script_choice_result = pad;
                } else {
                    idx--;
                    stop = 1;
                }
            }
            break;
        case 52:
            NEED_ACTOR(3);
            NEED_ACTOR(4);
            if (script_get_actor(args[4], &e1) != 0 || args[5] == 0)
                e1 = 0;
            SEND(0x76, e1);
            break;
        case 53:
            NEED_ACTOR(3);
            if (args[3] != 0)
                e0->field_100 &= ~0x20;
            else
                e0->field_100 |= 0x20;
            break;
        case 20:
            NEED_ACTOR(3);
            if (script_get_actor(args[3], &e1) != 0 && e1 != 0)
                continue;
            SEND(0x40, e1);
            break;
        case 28:
            NEED_ACTOR(3);
            actor_change_model(e0, args[3]);
            if (e0->kind == KIND_PLAYER)
                ((ShieldAttachFn)shield_effect_attach)(e0, model_first_atomic(e0->anim->clump), 0.03f, 0x80ffa0a0, 0.2f, 8);
            anim_set_clip(e0->anim, 1, 1);
            break;
        case 24:
            NEED_ACTOR(3);
            actor_send_message(e0, 0, 0x8b, args[3], (void *)args[4]);
            break;
        case 25:
            NEED_ACTOR(3);
            e0->anim->rate = PF(4);
            break;
        case 26:
            NEED_ACTOR(3);
            if (e0->body != 0) {
                body_set_collision_param(e0, args[3] != 0);
                if (args[4] != 0)
                    body_enable_collision(e0);
                else
                    body_disable_collision(e0);
            }
            break;
        case 27:
            NEED_ACTOR(3);
            SEND(0x86, args);
            break;
        case 29:
            NEED_ACTOR(3);
            SEND(0x46, args);
            break;
        case 30:
            if (script_skip_switch != 0 && (flags & 2) == 0)
                continue;
            NEED_ACTOR(3);
            SEND(MSG_CHANGE_STATE, args);
            break;
        case 23:
            NEED_ACTOR(3);
            SEND(MSG_CANCEL_ACTIONS, 0);
            break;
        case 44:
            NEED_ACTOR(3);
            SEND(MSG_DELETE, 0);
            break;
        case 18: {  /* spawn args[3] items of type args[2] into the player's inventory */
            int n = args[3];

            while (n--) {
                e0 = item_spawn(args[2]);
                if (e0 != 0)
                    player_add_inventory_item((Player *)controlled_actor, (Weapon *)e0);
            }
            break;
        }
        case 45:
            e0 = (Actor *)inventory_find(args[2]);
            if (e0 != 0)
                SEND(MSG_DELETE, args[3]);
            break;
        case 55:
            journal_state_flag = 1;
            journal_goals[args[2] / 16] |= 1 << (args[2] * 2);
            break;
        case 56:
            if (args[2] == -1) {
                Actor *a;

                for (a = kind_lists[KIND_CREATURE].first; a != 0; a = a->next_of_kind) {
                    if (a->anim == 0 || a->anim->group == 0)
                        continue;
                    if (args[3] != 0) {
                        a->flags |= 0xc;
                        a->flags2 |= 1;
                    } else if (a->flags2 & 1) {
                        a->flags &= ~0xc;
                        a->flags2 &= ~1;
                    }
                }
            } else {
                Actor *t;
                if (script_get_actor(args[2], &t) != 0)
                    continue;
                if ((unsigned int)(t->kind - KIND_ACTOR_SPAWN) < 2) {
                    Actor *spawner = t;

                    for (t = kind_lists[KIND_CREATURE].first; t != 0; t = t->next_of_kind) {
                        if (ACTOR_FIELD(t, Actor *, 0x178) != spawner)
                            continue;
                        if (args[3] != 0) {
                            t->flags |= 0xc;
                            t->flags2 |= 1;
                        } else if (t->flags2 & 1) {
                            t->flags &= ~0xc;
                            t->flags2 &= ~1;
                        }
                    }
                } else if (args[3] != 0) {
                    t->flags |= 0xc;
                    t->flags2 |= 1;
                } else if (t->flags2 & 1) {
                    t->flags &= ~0xc;
                    t->flags2 &= ~1;
                }
            }
            break;
        case 58: {
            ScriptHit hit;

            e1 = owner;
            NEED_ACTOR(3);
            if (script_get_actor(args[3], &e1) != 0)
                continue;
            {
                ScriptHit t;

                memset(&t, 0, sizeof(t));
                t.a = args[4];
                t.b = args[5];
                t.c = args[6];
                hit = t;
            }
            actor_send_message(e0, e1, MSG_HIT, (int)&hit, 0);
            break;
        }
        case 54:    /* set bit 2n+1 of the pair array (journal_goals) */
            {   /* matches word for word, but only with these loops that never go round (see above) */
                int z = 0, k = 0;
                int *p = 0, *q = 0;
                int m = 0;
                int n = args[2];

                p = &journal_goals[n / 16];
                m = 1 << (n * 2 + 1);
                while (z)
                    ;
                q = p;
                *q |= m;
                do {
                    if (k)
                        e0 = 0;
                } while (z);
                do { } while (z);
                if (k)
                    *q = 0;
            }
            break;
        case 69:
            pad_set_vibration_large(0, 0);
            pad_set_vibration_small(0, 0);
            cinematic_reset_pads();
            if (script_skip_switch != 0 && (ACTION_FLAGS & 2) == 0)
                continue;
            if (file_exists(movie_names[args[2]]) != 0)
                movie_play(movie_names[args[2]], 1);
            else
                movie_finish_trigger(0xff);
            break;
        case 60:
            journal_state_flag = 1;
            journal_add_entry(args[2], args[4], args[3], args[6], args[5], args[7]);
            break;
        case 61:
            portals_update();
            {
                int previous = args[3];

                if (previous != -1 && world_sections[previous].loaded != 0) {
                    section_unload(previous);
                    world_sections[previous].flags |= 1;
                }
            }
            {
                int section = args[2];

                if (section == -1)
                    break;
                if (world_sections[section].loaded == 0) {
                    section_request_load(section);
                    section_build(section, 0);
                }
            }
            world_section_at(&game_camera);
            script_load_world_section(args[2], args[3]);
            break;
        case 59:
            journal_add_email(args[3], args[2], args[4]);
            break;
        case 19:
            NEED_ACTOR(3);
            SEND(0x50, args);
            break;
        case 77:
            NEED_ACTOR(3);
            SEND(args[3], 0);
            stop = args[4];
            break;
        case 76:
            if (save_game_flag == 0)
                checkpoint_timer = 60;
            save_game_to_memory(game_state, 0x49);
            checkpoint_present = 1;
            break;
        case 22:
            if (script_get_actor(args[2], &e1) != 0)
                continue;
            actor_send_message(e1, e0, 0x51, (int)cursor, 0);
            break;
        case 31:
            NEED_ACTOR(3);
            SEND(0x55, args[3]);
            break;
        case 32:
            toggle_abs[0] = (args[2] == 0);
            break;
        case 34:
            NEED_ACTOR(3);
            SEND(0x56, args[3]);
            break;
        case 35:
            NEED_ACTOR(3);
            SEND(0x54, args[3]);
            break;
        case 36:
            NEED_ACTOR(3);
            if (args[3] != 0)
                actor_enable_gravity(e0);
            else
                actor_disable_gravity(e0);
            break;
        case 33:
            NEED_ACTOR(3);
            SEND(0x59, &args[3]);
            break;
        case 94:
            NEED_ACTOR(4);
            if (script_get_actor(args[2], &e1) != 0)
                continue;
            SEND(0x68, e1);
            break;
        case 3:     /* label: a jump target; reached in line it does nothing... */
            idx = script_resolve_label(idx, args[2], (ScriptAction *)actions, count);
            break;
        case 12:
            idx = script_resolve_label(idx, cnd_test_triggers(args), (ScriptAction *)actions, count);
            break;
        case 9:
            idx = script_resolve_label(idx, cnd_test_damage_type(e0, args), (ScriptAction *)actions, count);
            break;
        case 6:
            idx = script_resolve_label(idx, cnd_test_actor_health(e0, args), (ScriptAction *)actions, count);
            break;
        case 5:
            NEED_ACTOR(3);
            idx = script_resolve_label(idx, cnd_test_actor_attacked(e0, args), (ScriptAction *)actions, count);
            break;
        case 7:
            idx = script_resolve_label(idx, cnd_test_actor_state(e0, args), (ScriptAction *)actions, count);
            break;
        case 10:
            idx = script_resolve_label(idx, cnd_test_inventory(args), (ScriptAction *)actions, count);
            break;
        case 11:
            idx = script_resolve_label(idx, cnd_test_item_in_hand(e0, args), (ScriptAction *)actions, count);
            break;
        case 13:    /* end of the list */
            idx = count;
            break;
        case 8:
            if ((script_choice_result & args[2]) != 0)
                idx = script_resolve_label(idx, args[3], (ScriptAction *)actions, count);
            else
                idx = script_resolve_label(idx, args[4], (ScriptAction *)actions, count);
            break;
        case 64:
            NEED_ACTOR(3);
            SEND(0xc, args);
            break;
        case 66:
            NEED_ACTOR(3);
            if (script_skip_switch != 0 && (ACTION_FLAGS & 2) == 0) {
                RwV3d *point = path_point_by_index(args[3]);

                actor_set_position(e0, point, e0->attach != 0 ? path_point_position(e0->attach) : (RwMatrix *)&e0->right);
                continue;
            }
            actor_move_to_point(e0, (PathAction *)args);
            break;
        case 62: {
            StickFrame *stick = actor_chase_stick_frame();
            Actor *t = actor_by_decl_index(args[2]);
            RwMatrix m;
            RwV3d stick_dir, dir, up;

            matrix_identity(&m);
            stick->direction.y = 0.0f;
            copy_vec(&stick_dir, (RwV3d *)&stick->direction);
            copy_vec(&dir, &stick_dir);
            set_vec(&up, 0.0f, 1.0f, 0.0f);
            actor_face_direction(&m, &dir, &up);
            set_rows(t, &m);
            break;
        }
        case 63:
            if (args[2] != 0)
                actor_set_chase_stick_steering(0);
            else
                actor_set_chase_stick_steering(1);
            break;
        case 51:
            message_box_show(string_lookup(script_texts, args[2]), 0, 0, 0, 0);
            break;
        case 50:
            NEED_ACTOR(3);
            if (args[3] == 0)
                continue;
            message_box_show(inner_thought_find(args[3]), 0, 0, 0, 0);
            break;
        case 47:
            actor_send_message(controlled_actor, 0, 0x67, (int)&args[2], 0);
            break;
        case 49:
            actor_send_message(controlled_actor, 0, 0x8a, (int)&args[2], 0);
            break;
        case 88:
            camera_set_shake_enabled(&game_camera, 1);
            camera_shake(&game_camera, PF(4), PF(5), PF(6), PF(3));
            break;
        case 82:
            set_follow_distance(PF(3), PF(4), PF(5), PF(6));
            break;
        case 83:
            formation_set_data(args[2], args[4], PF(4));
            break;
        case 84:
            game_over_set(args[2], args[4], args[3]);
            if (args[3] < 0)
                break;
            game_over_set_state(0, 0, 0, args[3], 255, 0, 1);
            break;
        case 93:
            NEED_ACTOR(3);
            if (e0->kind != KIND_CREATURE)
                continue;
            SEND(0x6a, &args[3]);
            break;
        case 75:
            NEED_ACTOR(3);
            if (e0->kind != KIND_PROP)
                continue;
            actor_send_message(e0, 0, 0x6c, (int)&args[3], &args[4]);
            break;
        case 78: {
            Actor *t = actor_by_decl_index(args[2]);
            int max;
            boss_health_bar_set(t);
            if (t == 0)
                break;
            actor_send_message(t, 0, MSG_SHIELD, (int)&max, 0);
            boss_health_bar_set_max(max);
            break;
        }
        case 79: {
            int data[1];

            data[0] = args[3];
            NEED_ACTOR(3);
            SEND(0x8c, data);
            break;
        }
        case 81: {
            int data[1];

            NEED_ACTOR(3);
            data[0] = 0;
            if (args[3] == 0)
                data[0] = 0x1000;
            if (args[4] == 0)
                data[0] |= 0x2000;
            if (args[5] == 0)
                data[0] |= 0x4000;
            SEND(0x92, data);
            break;
        }
        case 98:
            NEED_ACTOR(3);
            ACTOR_FIELD(e0, int, 0x2a4) = args[3];
            ACTOR_FIELD(e0, float, 0x2ac) = PF(5);
            break;
        case 21: {
            int a = args[2], b = args[3];
            RwV3d pos;

            set_vec(&pos, PF(5), PF(6), PF(7));
            automap_label(a, b, &pos);
            break;
        }
        case 65:
            motion_blur_set(PF(3), PF(4));
            break;
        case 96:
            player_idle_frozen = args[2];
            break;
        case 90: {
            ScriptPoint a;
            {
                ScriptPoint t;

                memset(&t, 0, sizeof(t));
                t.x = PF(5);
                t.y = PF(4);
                a = t;
            }
            ScriptPoint b;
            {
                ScriptPoint t;

                memset(&t, 0, sizeof(t));
                t.x = PF(7);
                t.y = PF(6);
                b = t;
            }
            static_set(args[2], (float *)&a, (float *)&b, args[7], PF(9));
            break;
        }
        case 67:
            player_set_breathing(args[2], args[3], args[4]);
            break;
        case 57:
            NEED_ACTOR(3);
            if (e0->kind != KIND_CREATURE)
                continue;
            SEND(0x93, args);
            break;
        case 89:
            if (args[2] != 0) {
                menu_wait_cinematic = 1;
                MENU_VIEW()->page = 0;
                screen_push_enter(9, 1);
                game_sub_mode = 0;
            } else {
                menu_wait_cinematic = 0;
                MENU_VIEW()->page = 3;
                screen_pop_to_game();
            }
            break;
        case 41:
            decal_clear_jump();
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
        case 74:
            NEED_ACTOR(3);
            oneshot_prefetch(args[3], (int)e0, args[4]);   /* the actor address lands in the volume argument (open: probably an original quirk; the code is the checked one) */
            break;
        case 70:
            oneshot_play_prefetched(args[2]);
            break;
        case 42:
            oneshot_clear_prefetched(args[2]);
            break;
        case 48:
            player_set_weapon_enabled(args[2], args[3], args[4]);
            break;
        case 102:
            pad_set_vibration_large(0, 0);
            pad_set_vibration_small(0, 0);
            cinematic_reset_pads();
            movie_play("fmv/Ch7/Ch7Endin.pss", 1);
            movie_play("fmv/Ch0/PROCRDTS.pss", 1);
            level_requested = 0;
            return 0;
        case 86: {
            Actor *t = actor_by_decl_index(args[2]);
            if (t == 0)
                break;
            if ((unsigned int)(t->kind - KIND_PLAYER) < 3)
                ACTOR_FIELD(t, void *, 0x1a0) = (void *)args[3];
            break;
        }
        case 0:
        case 1:
        case 2:
        case 4:
            break;
        }
        /* an action that ran: the stop flags, then the debug line */
        if (ACTION_FLAGS & 1)
            stop = 1;
        if (amask & 0x40)
            stop = 0;
        {
            int owner_model = 0;
            int cur_model;

            if (owner != 0 && owner->anim != 0)
                owner_model = owner->anim->group;
            cur_model = 0;
            if (e0 != 0 && e0->anim != 0)
                cur_model = e0->anim->group;
            debug_printf("%s sent %s to %s\n", model_records[owner_model].name, script_action_names[ACTION_ID],
                         model_records[cur_model].name);
            if (stop != 0 && owner_model != cur_model)
                debug_printf("ACTIONS TAKEN OVER BY %s\n", model_records[cur_model].name);
        }
    }
    if (stop != 0) {
        int data[4];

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
    return 0;
}
