/* cone.h: the view and facing cone tests and the target checks built on
 * them (0x195bd0-0x196a90). */
#ifndef CONE_H
#define CONE_H
#include "rlh.h"
#include "actor.h"

/* Whether `to` can be seen from `from` along a clear line (the 0x7f / 0x7e
 * messages give the two ends; walls by collision_line_clear, then actors
 * by a segment search). a2 and a3 widen what blocks the line (open). */
int line_of_sight(Actor *from, Actor *to, int a2, int a3);   /* 0x195bd0 */

/* Whether `target` can be targeted by `self` within `max_distance`: the
 * distance goes to *distance. `flags`: 4 skips the height test (target
 * within 1.0 in y), 0x10 skips targets whose flags2 bit 12 is set, 0x20
 * skips type 0x19 (verified from the disassembly; meanings inferred). */
int actor_can_target(float max_distance, Actor *self, Actor *target, float *distance, unsigned int flags);   /* 0x195cd8 */

/* The cone tests: `angle` is the full angle in degrees, 360 or more always
 * passes. *behind (may be 0) is cleared, then set to 1 when the point is
 * outside the cone but not behind the viewer (dot >= 0; inferred). */
int actor_point_in_facing_cone(float angle, Actor *viewer, RwV3d *point, int *behind);   /* 0x1968c0 */

/* Picks a target for `self` among the actors of the classes in `cls` (see
 * src/actor_find_target.c for `prefer`, `flag`, `angle`, `range`). Callers
 * holding a Player, Creature or Npc pass the record as an Actor *
 * (verified: its definition and the disassembly). */
Actor *actor_find_target(Actor *self, int cls, Actor *prefer, int flag, float angle, float range);   /* 0x196048 */
int actor_in_view_cone(float angle, Actor *viewer, Actor *target, int *behind);   /* 0x1966b8; behind (may be 0) gets 0, or 1 when the target is outside the cone but in front of the viewer's side (dot >= 0; inferred) */

#endif
