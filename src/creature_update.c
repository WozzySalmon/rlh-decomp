/* creature_update 0x123938: one update of a creature. The first-update
 * housekeeping (AI record, formation, timeout, regeneration, timers,
 * death), the boss behaviours, then the AI state machine: one case per
 * state (Creature.state), each a step of a walk, a clip, an attack or a
 * script, ending by setting the next state. Every case returns; the ones
 * that finish a walk set CREATURE_STATE_IDLE. Labels: verified from the
 * disassembly unless marked. */
/* Built seeing actor_send_message with an int result, as include/actor.h had it until 2026-11-20 (inferred:
 * with the void declaration this file's compiled C leaves another value in v0 at a later call, and the replays
 * differ at update 131 of playthrough-20261107-044514/u0124343-C2D78a, a creature's actions_count). With this
 * defined, actor.h declares it with an int result. */
#define ACTOR_SEND_MESSAGE_SEEN_INT
#include "script.h"
#include "actor_kind.h"
#include "sound.h"
#include "creature_update.h"
#include "anim.h"
#include "screen.h"
#include "maths.h"
#include "trigger.h"
#include "path.h"
#include "gameplay.h"
#include "weapon.h"

#define CREATURE_TIMER(c) (*(float *)&(c)->field_250)    /* seconds, counted down in 1/30 steps (creature_init clears it) */
#define CREATURE_REACH(c) (*(float *)&(c)->field_1d0)    /* the radius / speed a walk state is given (cts_change_actor_state command 14) */
#define CREATURE_AI(c)    ((AiRecord *)(c)->link)        /* +0x24c really holds the AI record (creature_ai_record) */
#define STEP 0.033333335f                                 /* 1/30 second */

#define OFF(f, o) typedef char creature_update_assert_##f[(((int)&((Creature *)0)->f) == (o)) ? 1 : -1];
OFF(life_flags, 0x170) OFF(actions_count, 0x1b8) OFF(actions_mask, 0x1c0) OFF(attack_cache, 0x1c4)
OFF(held_item, 0x1e4) OFF(hold_trigger, 0x1ec) OFF(voice_handle, 0x204) OFF(enable_flag, 0x208)
OFF(regen_amount, 0x220) OFF(field_240, 0x240) OFF(field_250, 0x250) OFF(state, 0x270)
OFF(prev_state, 0x274) OFF(target, 0x27c) OFF(move_target, 0x280) OFF(route_goal, 0x294)
OFF(link, 0x24c) OFF(partner, 0x23c) OFF(ai_flags, 0x238) OFF(formation_index, 0x230)

static RwV3d *position_of(Actor *a)
{
    return a->attach ? actor_target_position(a->attach) : &a->pos;
}

void creature_update(Actor *actor)
{
    Creature *c = (Creature *)actor;
    AiRecord *ai;
    AiInfo *info;
    int state;
    int regen;
    float limit, value, t;
    RwV3d point, from;
    char frame_pad[48];   /* the original's frame is 192 bytes; a callee stores a pointer into its own stack in a new actor (actor_init, kind 19 +0x258), so the frame size shows in memory */

    __asm__ __volatile__("" : : "r"(frame_pad) : "memory");
    if (c->flags & 2) {
        if (c->link == 0)
            c->link = (struct CreatureLink *)creature_ai_record(c->type, c->anim->group);
        if (c->formation_index >= 0) {
            if (!creature_join_formation(c))
                c->formation_index = -1;
        }
    }
    if (c->life_flags & 0x10000000)
        creature_timeout_delete(c);
    c->flags2 &= 0xfffff9ff;
    if (c->state != CREATURE_STATE_MELEE && c->target)
        actor_send_message(c->target, actor, 0x4a, 0, 0);
    if (!trigger_get(c->enable_flag)) {
        creature_set_clip(c, 1, 0x11);
        return;
    }

    ai = CREATURE_AI(c);
    regen = c->regen_amount;
    info = ai->info;
    if (regen) {
        if (update_counter % 30 == 0) {
            state = c->state;
            if (state != CREATURE_STATE_KNOCKED && state != CREATURE_STATE_SIDE_HIT && state != CREATURE_STATE_GET_UP) {
                limit = (float)c->field_180 * ((float)c->field_21c * 0.01f);
                if ((float)c->field_240 < limit) {
                    value = (float)(c->field_240 + regen);
                    if (value < limit)
                        t = value;
                    else
                        t = limit;
                    c->field_240 = (int)t;
                }
            }
        }
    }
    if (CREATURE_TIMER(c) > 0.0f)
        CREATURE_TIMER(c) = CREATURE_TIMER(c) - STEP;

    if (c->health <= 0 && !(c->state & CREATURE_STATE_DEAD_MASK)) {
        creature_enter_dead_state(c);
    } else if (ai->word_0c == 3) {
        int handled = 0;
        switch (c->anim->group) {
        case 0x57: handled = boss57_update(c, boss_stage); break;
        case 0x58: handled = boss58_update(c, boss_stage); break;
        case 0x5a: handled = boss5a_update(c, boss_stage); break;
        case 0x5b: handled = boss_bfg_behaviour(c, boss_stage); break;
        case 0x5c: handled = boss5c_update(c, boss_stage); break;
        case 0x5e: handled = boss5e_update(c, boss_stage); break;
        }
        if (handled)
            return;
    }

    state = c->state;
    switch (state) {
    case CREATURE_STATE_KNOCKED:
        creature_reaction_update(c, 0, 1);
        return;
    case CREATURE_STATE_SIDE_HIT:
        creature_reaction_update(c, 1, 1);
        return;
    case CREATURE_STATE_STAGGER:
        creature_reaction_update(c, 1, 0);
        return;
    case CREATURE_STATE_LIGHT_HIT:
    case CREATURE_STATE_GET_UP:
        if (!actor_clip_done(actor))
            return;
        c->anim->rate = 1.0f;
        if (c->prev_state == CREATURE_STATE_LIGHT_HIT || c->prev_state == CREATURE_STATE_NONE || c->prev_state == CREATURE_STATE_STAGGER)
            goto idle;
        creature_set_state(c, c->prev_state);
        return;
    case CREATURE_STATE_ALARM:
        creature_alert(c);
        return;
    case CREATURE_STATE_WALK_CLIP:
        actor_step_walk_clip(actor, 0x29, c->armor->field_04);
        return;
    case CREATURE_STATE_RUN_CLIP:
        actor_step_run_clip(actor, 0x2a, c->armor->field_08);
        return;
    case CREATURE_STATE_TURN:
        actor_play_and_turn_in_place(actor, 0x12, c->armor->field_10);
        return;
    case CREATURE_STATE_TURN_BACK:
        actor_play_and_turn_in_place_reverse(actor, 0x11, c->armor->field_10);
        return;
    case CREATURE_STATE_TURN_TO_POINT:
        if (actor_turn_toward_point(actor, &c->move_target, 0))
            c->state = CREATURE_STATE_IDLE;
        return;
    case CREATURE_STATE_TURN_TO_TARGET:
        if (c->target) {
            if (!actor_turn_toward_point(actor, position_of(c->target), 0))
                return;
        }
        creature_set_clip(c, 1, 0x11);
        goto idle;
    case CREATURE_STATE_WAIT_ATTACK:
        if (c->anim->clip != 1) {
            actor_start_clip(actor, 1, 0x11);
            return;
        }
        c->field_248 = c->field_248 - STEP;
        if (!(c->field_248 <= 0.0f))
            return;
        if (c->target) {
            creature_set_state(c, CREATURE_STATE_ATTACK);
            return;
        }
        goto idle;
    case CREATURE_STATE_VOICE:
        if (c->anim->clip != 0xa9)
            creature_set_clip(c, 1, 0x11);
        if (voice_over_is_playing(c->voice_handle))
            return;
        creature_set_state(c, c->prev_state);
        c->hold_trigger = 0;
        return;
    case CREATURE_STATE_WAIT:
        if (c->flags2 & 0x1000000) {
            if (actor_clip_on_event_frame(actor))
                creature_queued_shake(c);
        }
        if (c->anim->clip == 0xd0) {
            int frame = actor_clip_frame(actor);
            if (frame != (int)(anim_clip_length(c->anim) * 30.0f))
                return;
            c->field_1e8 = c->field_1e8 - 1.0f;
            if (!(c->field_1e8 < 1.0f))
                return;
            c->anim->playing = 0;
            creature_set_state(c, c->prev_state);
            return;
        }
        if (!actor_clip_done(actor))
            return;
        creature_set_state(c, c->prev_state);
        return;
    case CREATURE_STATE_WAIT_TRIGGER: {
        int done = 0;
        if (c->anim->clip != 0xa9)
            creature_set_clip(c, 1, 0x11);
        if (c->hold_trigger)
            done = trigger_get(c->hold_trigger) != 0;
        t = c->field_1e8;
        if (t > 0.0f) {
            t = t - STEP;
            done = 1;
            c->field_1e8 = t;
            if (!(t <= 0.0f))
                done = 0;
        } else if (t < 0.0f) {
            t = t + 1.0f;
            done = 1;
            c->field_1e8 = t;
            if (!(t >= 0.0f))
                done = 0;
        }
        if (!done)
            return;
        creature_set_state(c, c->prev_state);
        c->field_1e8 = 0.0f;
        c->hold_trigger = 0;
        return;
    }
    case CREATURE_STATE_GUARD_ENTER:
        if (!actor_clip_done(actor))
            return;
        actor_start_clip(actor, 0xa9, 0x11);
        creature_set_state(c, CREATURE_STATE_GUARD_READY);
        return;
    case CREATURE_STATE_USE_ITEM:
    case CREATURE_STATE_USE_ITEM_ALT:
        if (c->anim->clip != 0x7b)
            actor_start_clip(actor, 0x7b, 0x12);
        if (!actor_clip_on_event_frame(actor))
            return;
        if (c->held_item)
            actor_send_message(c->held_item, actor, MSG_START, c->state == CREATURE_STATE_USE_ITEM_ALT, 0);
        c->prev_state = CREATURE_STATE_IDLE;
        c->state = CREATURE_STATE_WAIT;
        return;
    case CREATURE_STATE_MOVE_DIRECT:
        if (actor_move_direct(actor, &c->move_target, CREATURE_REACH(c)))
            goto idle;
        return;
    case CREATURE_STATE_AMBUSH:
    case CREATURE_STATE_AMBUSH_COVER:
    case CREATURE_STATE_AMBUSH_BEHIND:
        creature_ambush_wait(c);
        return;
    case CREATURE_STATE_LOOK_AROUND:
        creature_look_around(c);
        return;
    case CREATURE_STATE_NONE:
        return;
    case CREATURE_STATE_FORMATION:
        creature_formation_step(c);
        return;
    case CREATURE_STATE_HEAL:
        if (c->health != c->armor->max_health)
            return;
        creature_set_state(c, CREATURE_STATE_IDLE);
        if (c->link == (struct CreatureLink *)&creature_default_ai_record)
            c->link = (struct CreatureLink *)creature_ai_record(c->type, c->anim->group);
        return;
    case CREATURE_STATE_IDLE:
    case CREATURE_STATE_GUARD_INACTIVE:
    case CREATURE_STATE_GUARD_READY:
        creature_idle_update(c);
        return;
    case CREATURE_STATE_ACTIONS: {
        void *actions = (void *)c->override_state;
        Actor *result = (Actor *)script_run_actions(actor, actions, c->actions_count, c->actions_mask,
                                                    &c->actions_cursor);
        if (result == actor)
            return;
        if (actions != (void *)c->override_state)
            return;
        c->override_state = 0;
        if (c->state != CREATURE_STATE_ACTIONS)
            return;
        if (c->field_18c == -1) {
            if (c->prev_state == CREATURE_STATE_GUARD_INACTIVE || c->prev_state == CREATURE_STATE_GUARD_READY)
                c->state = c->prev_state;
            else
                c->state = CREATURE_STATE_IDLE;
            return;
        }
        c->state = CREATURE_STATE_ROUTE;
        if (result)
            return;
        if (!(c->actions_mask & 1))
            return;
        path_node_run_actions(actor, (PathNode *)c->route_goal);
        return;
    }
    case CREATURE_STATE_ATTACK:
        if (info->flags & 0x40) {
            if (!creature_hunt_step(c))
                return;
            if (c->anim) {
                if (c->anim->clip != 0xa9) {
                    AttackRecord *rec = creature_attack_by_index(c->type, creature_pod_attacks, ((Actor *)c)->model, 0);
                    if (!rec) {
                        c->state = CREATURE_STATE_SELF_DESTRUCT;
                        CREATURE_TIMER(c) = 1.0f;
                        return;
                    }
                    actor_start_clip(actor, rec->clip, 0x12);
                    CREATURE_TIMER(c) = anim_clip_length(c->anim) + 1.0f;
                    c->anim->root_scale = 0.0f;
                }
            }
            c->state = CREATURE_STATE_SELF_DESTRUCT;
            c->flags2 |= 0x10000;
            return;
        }
        if (!(info->flags & 0x1f)) {
            creature_flee_or_hold(c);
            return;
        }
        if (!creature_sight(c))
            return;
        if (c->attack_cache == 0)
            goto set_idle_state;
        if (creature_gun_ready(c)) {
            AttackRecord *rec = (AttackRecord *)c->attack_cache;
            actor_start_clip(actor, rec->clip, ((int *)rec)[5] == 6 ? 0x401 : 2);
            c->flags2 &= 0xffffbfff;
            c->state = CREATURE_STATE_MELEE;
            return;
        }
        if (c->anim && c->anim->clip == 0x36)
            actor_start_clip(actor, 0x9b, 1);
        return;
    case CREATURE_STATE_MELEE:
        creature_melee_hit(c);
        return;
    case CREATURE_STATE_ALERT_CLIP:
        if (!actor_clip_done(actor))
            return;
        if (c->target) {
            creature_set_state(c, CREATURE_STATE_ATTACK);
            return;
        }
        goto idle;
    case CREATURE_STATE_DEAD_FADE:
        creature_dead_fade_step(c);
        return;
    case CREATURE_STATE_DEATH_CLIP:
        c->partner = 0;
        c->anim->upper_playing = 0;
        if (!actor_clip_done(actor))
            return;
        if (actor->owner) {
            if (actor->owner->kind == KIND_SCOUT_SPAWNER && *(Actor **)((char *)actor->owner + 0x1d8) == actor)
                creature_place_pods(actor->owner);
        }
        ai = creature_ai_record(c->type, c->anim->group);
        info = ai->info;
        if ((c->flags2 & 0x40) && c->anim->clip != 0xdf) {
            if ((int)info->flags < 0) {
                c->state = CREATURE_STATE_DEAD_FADE;
                creature_self_destruct(c);
            } else {
                c->state = CREATURE_STATE_DEAD;
            }
            return;
        }
        c->flags &= 0xfeffffff;
        if (c->death_effect == 0)
            return;
        if (c->anim->clip == 0xdf)
            return;
        effect_start(actor, c->death_effect, position_of(actor), 0, 0.0f, 0);
        return;
    case CREATURE_STATE_WALK_TO_POINT:
        if (actor_walk_until_distance(actor, &c->move_target, CREATURE_REACH(c)))
            goto idle;
        return;
    case CREATURE_STATE_WALK_PATH:
        if (path_step_walk(actor, &c->move_target, CREATURE_REACH(c)))
            goto idle;
        return;
    case CREATURE_STATE_RUN_PATH:
        if (path_step_run(actor, (PathNode *)&c->move_target, CREATURE_REACH(c)))
            goto idle;
        return;
    case CREATURE_STATE_KEEP_AWAY:
        if (actor_keep_away(actor, &c->move_target, CREATURE_REACH(c)))
            goto idle;
        return;
    case CREATURE_STATE_KEEP_AWAY_ATTACK:
        if (!actor_keep_away(actor, &c->move_target, CREATURE_REACH(c)))
            return;
        if (c->target) {
            creature_attack_target(c, c->target);
            return;
        }
        goto idle;
    case CREATURE_STATE_CALL_FOR_HELP:
        creature_follow_path_target(c);
        return;
    case CREATURE_STATE_ROUTE_RUN:
        if (path_follow_step(actor, 0))
            c->state = CREATURE_STATE_IDLE;
        return;
    case CREATURE_STATE_ROUTE_WALK:
        if (path_follow_step(actor, 1))
            c->state = CREATURE_STATE_IDLE;
        return;
    case CREATURE_STATE_SEARCH:
        creature_search(c);
        return;
    case CREATURE_STATE_GO_TO_GOAL:
        if (creature_find_attack_target(c))
            return;
        if (actor_follow_route_to_point(actor, &c->move_target))
            return;
        goto idle;
    case CREATURE_STATE_ROUTE:
        if (creature_find_attack_target(c))
            return;
        if (!path_follow_step(actor, c->field_1f4))
            return;
        goto idle;
    case CREATURE_STATE_LEAP:
    case CREATURE_STATE_JUMP:
        creature_jump_update(c);
        return;
    case CREATURE_STATE_FALL:
        if (!actor_clip_done(actor))
            return;
        body_enable_collision(actor);
        if (c->health > 0)
            goto idle;
        {
            int clip = creature_start_death_clip(c);
            if (clip)
                actor_start_clip(actor, clip, 0x12);
        }
        c->state = CREATURE_STATE_DEATH_CLIP;
        if (c->held)
            c->held[5] = 0;
        return;
    case CREATURE_STATE_JUMP_BACK:
        if (c->anim->clip != 0x8f) {
            actor_start_clip(actor, 0x8f, 0x12);
            return;
        }
        if (!actor_clip_done(actor))
            return;
        c->state = CREATURE_STATE_WAIT_ATTACK;
        c->field_248 = 0.5f;
        return;
    case CREATURE_STATE_FLEE:
        if (c->anim->clip != 0xe5) {
            actor_start_clip(actor, 0xe5, 0x11);
            return;
        }
        if (c->anim->frame <= c->anim->record->loop_frame)
            return;
        c->field_248 = c->field_248 - STEP;
        if (c->field_248 >= 0.0f) {
            c->flags2 |= 0x200;
            if (!c->target)
                return;
            point = *position_of(c->target);
            actor_turn_at_rate(actor, &point, 0, c->armor->field_10);
            return;
        } else {
            int close = 0;
            CREATURE_TIMER(c) = 3.0f;
            if (c->target) {
                from = *position_of(actor);
                point = *position_of(c->target);
                close = vu0_distance(&from, &point) < 5.0f;
            }
            if (close) {
                creature_attack_target(c, c->target);
                return;
            }
            creature_play_alert_clip(c, 100);
            c->ai_flags |= 1;
            return;
        }
    case CREATURE_STATE_WEAPON_USE:
        if (c->anim->clip != 0x62)
            actor_start_clip(actor, 0x62, 0x12);
        if (actor_clip_on_event_frame(actor)) {
            Actor *held = c->held_item;
            if (held->type == 0x3b) {
                actor_send_message(held, actor, 0x4e, 0, 0);
            } else {
                actor_send_message(held, actor, MSG_TAKE_ITEM, 0, 0);
                creature_attach_weapon(c, c->held_item, c->type != 0x1f ? 0x433 : 0x3fc);
                if (actor_is_weapon(c->held_item)) {
                    char *data = (char *)c->held_item + 0x168;
#define GUN_FIELD(name) (DATA_OWNER(Weapon, data)->name)
                    GUN_FIELD(damage) = (int)((float)GUN_FIELD(damage) * c->gun_damage_scale
                                                      * creature_damage_factor(c->template_model) + 0.5f);
                    GUN_FIELD(alt_damage) = (int)((float)GUN_FIELD(alt_damage) * c->gun_damage_scale
                                                      * creature_damage_factor(c->template_model) + 0.5f);
#undef GUN_FIELD
                }
                c->prev_state = CREATURE_STATE_IDLE;
            }
        }
        if (!actor_clip_done(actor))
            return;
        creature_set_state(c, c->prev_state);
        return;
    case CREATURE_STATE_DODGE:
        if (actor_clip_done(actor)) {
            CREATURE_TIMER(c) = 3.0f;
            if (!c->target)
                goto idle;
            c->ai_flags |= 1;
            creature_set_state(c, CREATURE_STATE_ATTACK);
            return;
        }
        c->flags2 |= 0x400;
        if (!c->target)
            return;
        c->flags2 |= 0x40000000;
        point = *position_of(c->target);
        actor_turn_at_rate(actor, &point, 0, c->armor->field_10);
        return;
    case CREATURE_STATE_AMBUSH_RUN:
        creature_ambush_run(c);
        return;
    case CREATURE_STATE_COVER_SHOOT:
        creature_cover_shoot(c);
        return;
    case CREATURE_STATE_SELF_DESTRUCT:
        if (CREATURE_TIMER(c) > 0.0f) {
            if (c->health > 1)
                return;
        }
        if (c->spawner && !(c->flags2 & 0x10000000))
            creature_spawned_count = creature_spawned_count - 1;
        creature_death_blast(c);
        c->state = CREATURE_STATE_DEAD;
        actor_delete(actor);
        return;
    case CREATURE_STATE_PATROL_ATTACK:
        creature_patrol_attack(c);
        return;
    default:
        return;
    }
set_idle_state:
    c->state = CREATURE_STATE_IDLE;
    return;
idle:
    creature_set_state(c, CREATURE_STATE_IDLE);
}
