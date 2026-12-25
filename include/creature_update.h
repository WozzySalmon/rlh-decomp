/* creature_update.h: what creature_update 0x123938 calls: the per-state
 * behaviours of the creature AI and the boss behaviours. Roles are the
 * export's names; argument lists are from the one call site here
 * (inferred) unless a source file defines them. */
#ifndef CREATURE_UPDATE_H
#define CREATURE_UPDATE_H
#include "creature.h"
#include "boss.h"

int boss57_update(Creature *creature, int stage);          /* 0x1094b8: the boss behaviours return nonzero when they have handled the update (verified) */
int boss57_state_message(Creature *creature, int stage, Actor *sender, int message, void *data, void *reply);   /* 0x109678 */
int boss57_charge(Creature *creature);                     /* 0x107de0: actor_close_in_on_target's result, nonzero when it has closed in (verified: boss57_melee_phase tests it) */
void boss57_slam_shake(Actor *boss, RwV3d *slam, RwV3d *target_pos, float radius, float damage, float shake, float falloff);   /* 0x108138 */
int boss57_muzzle_position(Creature *creature, int alt, RwV3d *out);   /* 0x107708 */
int boss_find_ambush(void);                                /* 0x107450 */
RwV3d *boss_far_point_from_target(RwV3d *out, Actor *target);   /* 0x1074f0 */
void boss57_run_attack(Creature *creature);                /* 0x1082f0 */
void boss57_arm(Creature *creature);                       /* 0x108030 */
void boss57_gun_phase(Creature *creature);                 /* 0x109040 */
void boss57_melee_phase(Creature *creature);               /* 0x108558 */
int boss58_update(Creature *creature, int stage);          /* 0x10ad98 */
int boss58_phase_hide(Creature *creature);                 /* 0x109b60: result returned by boss58_update (inferred) */
int boss58_phase_attack(Creature *creature);               /* 0x10a560: 0 while dying (verified) */
void boss58_enter_retreat(Creature *creature);              /* 0x109a68 (batch 49) */
void boss58_retreat_contact_bounce(Creature *boss, Actor *other);   /* 0x109790: the contact callback boss58_enter_retreat installs at Actor.on_contact; args from the disassembly (batch 49) */
void boss58_arm(Creature *creature);                       /* 0x1096a0 (batch 49) */
void boss58_fire(Creature *creature);                        /* 0x10a338 (batch 49) */
float boss58_phase_value(void);                            /* 0x109ae0: no arguments, reads the timers (inferred from the call) */
int boss5a_update(Creature *creature, int stage);          /* 0x10ae68 */
int boss_bfg_behaviour(Creature *creature, int stage);     /* 0x10f058 (model group 0x5b) */
void boss_bfg_attach_part(Creature *creature);             /* 0x10cac0 */
void boss_pick_nearest_target(Creature *creature);         /* 0x1075a0 */
void boss_find_shield(Creature *creature);                 /* 0x10c760 */
Actor *boss_bfg_phase1_attack(Creature *creature);         /* 0x10c7c0: the closest actor of kind 0x3a that answers message 114 with 0; 0 none (verified: disassembly; role inferred) */
int boss_move_toward_target(Creature *creature, int run, int a2, int a3, float speed, Actor *target);   /* 0x107860: moves the boss toward its target; nonzero when it has arrived (args inferred from boss_bfg_phase3's calls) */
RwV3d *boss_bfg_aim_at(RwV3d *out, Creature *boss, RwV3d *from, RwV3d *to, float y);   /* 0x10c958: returns out (verified); writes to *out whichever of the two points where the segment from `from` to `to` meets the sphere (centre `to`'s side, height y) is closer to `from` in the ground plane (the port's note, inferred; args inferred) */
int boss_bfg_phase1(Creature *creature);                   /* 0x10cdf0 */
int boss_bfg_phase2(Creature *creature);                   /* 0x10d9f0 */
int boss_bfg_phase3(Creature *creature);                   /* 0x10e520 */
int boss5c_update(Creature *creature, int stage);          /* 0x10fa50 */
void boss5c_mark(Creature *creature);                      /* 0x10f2c0: sets bit 4 of the actor's flags2 (verified) */
void boss5c_attack(Creature *creature);                    /* 0x10f2d0: the boss's strike: finds the direction to the player, asks his state (message 0x71), hits in state 3 (inferred; not written yet) */
int boss5e_turn_to_path(Creature *creature, RwV3d *point, int away);   /* 0x10bdc0: actor_turn_at_rate's result */
int boss5e_update(Creature *creature, int stage);          /* 0x10bfd8 */
void boss_state_reset(void);                               /* 0x10ff70: clears the boss globals at a level reset (verified) */
void boss_statics_init(void);                              /* 0x110038: empty (verified) */

int creature_join_formation(Creature *creature);           /* 0x126280: 0 when it could not join */
void creature_timeout_delete(Creature *creature);          /* 0x12e500 */
void creature_formation_step(Creature *creature);          /* 0x123500 */
void creature_alert(Creature *creature);                   /* 0x11c6b8 */
void creature_search(Creature *creature);                  /* 0x11c768 */
void creature_follow_path_target(Creature *creature);      /* 0x11c828 */
void creature_jump_update(Creature *creature);             /* 0x117100 */
void creature_flee_or_hold(Creature *creature);            /* 0x119310 */
int creature_hunt_step(Creature *creature);                /* 0x119528 */
int creature_ambush_run(Creature *creature);               /* 0x11a798: returns creature_ambush_pose's result on its last path (verified: jal then return, 2026-11-21); the other paths return nothing set */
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
extern AiRecord creature_default_ai_record AT(0x2b3d70);   /* the AI record a creature has before it is first updated (verified: creature_update compares with it) */
extern AttackRow creature_pod_attacks[] AT(0x2b5580);      /* attack table of the 0x40 AI flag's hunt (inferred) */

#endif
