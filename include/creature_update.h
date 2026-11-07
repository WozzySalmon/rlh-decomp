/* creature_update.h: what creature_update 0x123938 calls: the per-state
 * behaviours of the creature AI and the boss behaviours. Roles are the
 * export's names; argument lists are from the one call site here
 * (inferred) unless a source file defines them. */
#ifndef CREATURE_UPDATE_H
#define CREATURE_UPDATE_H
#include "creature.h"

int boss57_update(Creature *creature, int stage);          /* 0x1094b8: the boss behaviours return nonzero when they have handled the update (verified) */
int boss58_update(Creature *creature, int stage);          /* 0x10ad98 */
int boss5a_update(Creature *creature, int stage);          /* 0x10ae68 */
int boss_bfg_behaviour(Creature *creature, int stage);     /* 0x10f058 (model group 0x5b) */
int boss5c_update(Creature *creature, int stage);          /* 0x10fa50 */
int boss5e_update(Creature *creature, int stage);          /* 0x10bfd8 */

int creature_join_formation(Creature *creature);           /* 0x126280: 0 when it could not join */
void creature_timeout_delete(Creature *creature);          /* 0x12e500 */
void creature_formation_step(Creature *creature);          /* 0x123500 */
void creature_alert(Creature *creature);                   /* 0x11c6b8 */
void creature_search(Creature *creature);                  /* 0x11c768 */
void creature_follow_path_target(Creature *creature);      /* 0x11c828 */
void creature_jump_update(Creature *creature);             /* 0x117100 */
void creature_flee_or_hold(Creature *creature);            /* 0x119310 */
int creature_hunt_step(Creature *creature);                /* 0x119528 */
void creature_ambush_run(Creature *creature);              /* 0x11a798 */
void creature_ambush_wait(Creature *creature);             /* 0x11a848 */
void creature_cover_shoot(Creature *creature);             /* 0x11af28 */
void creature_patrol_attack(Creature *creature);           /* 0x11b9c8 */
void creature_attach_weapon(Creature *creature, Actor *weapon, int mode);   /* 0x11d310 (args inferred) */
void creature_death_blast(Creature *creature);             /* 0x11f028 */
void creature_place_pods(Actor *owner);                    /* 0x12c018: the actor above it that holds it (args inferred from creature_update) */
int actor_move_direct(Actor *actor, RwV3d *point, float speed);   /* 0x199ab8 (args as for path_step_walk) */
int creature_gun_ready(Creature *creature);                /* 0x122ec8 */
void creature_play_alert_clip(Creature *creature, int clip);   /* 0x117290 */
void creature_queued_shake(Creature *creature);            /* 0x115ab0 */
void body_enable_collision(Actor *actor);                  /* 0x1a9428 */
int actor_clip_on_event_frame(Actor *actor);               /* 0x192140 */
int path_node_run_actions(Actor *actor, int node);         /* 0x1c7598 */
int actor_play_and_turn_in_place(Actor *actor, int clip, float rate);   /* 0x198c50 */
int actor_play_and_turn_in_place_reverse(Actor *actor, int clip, float rate);   /* 0x198cb8 */
int actor_keep_away(Actor *actor, RwV3d *point, float distance);   /* 0x199408 */
int actor_walk_until_distance(Actor *actor, RwV3d *point, float distance);   /* 0x199710 */
int voice_over_is_playing(int handle);                     /* 0x155d50 */
void actor_step_walk_clip(Actor *actor, int clip, float speed);    /* 0x1988d8 */
int path_follow_step(Actor *actor, int node);              /* 0x198dd8 */
int path_step_walk(Actor *actor, RwV3d *point, float radius);      /* 0x199500 */
int actor_is_weapon(void *actor);                          /* 0x1b3eb8 */
float anim_clip_length(AnimState *anim);                   /* 0x19deb8 */
int script_run_actions(Actor *owner, void *actions, int count, int mask, int *cursor);   /* 0x1c8ab8 */
extern AiRecord creature_default_ai_record AT(0x2b3d70);   /* the AI record a creature has before it is first updated (verified: creature_update compares with it) */
extern AttackRow creature_pod_attacks[] AT(0x2b5580);      /* attack table of the 0x40 AI flag's hunt (inferred) */

#endif
