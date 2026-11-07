/* fire.h: the Fire entity's saved words (the rest of its record is not
 * named yet). Offsets from the disassembly (verified); roles from the
 * port's weapon-rules-2.md item 4. */
#ifndef FIRE_H
#define FIRE_H
#include "rlh.h"
#include "actor.h"
#include "save.h"

#define FIRE_TIMER(a)       ACTOR_FIELD(a, float, 0x1b4)   /* a timer, saved (inferred) */
#define FIRE_FLAGS(a)       ACTOR_FIELD(a, int, 0x1b8)     /* runtime flags: 1 burning, 2 just lit, 4 ramping up, 8 ramping down (the port's notes; saved) */
#define FIRE_RAMP(a)        ACTOR_FIELD(a, float, 0x1bc)   /* saved; fire_init leaves it, so what it holds is open */
#define FIRE_BURN_TIME(a)   ACTOR_FIELD(a, float, 0x1c0)   /* a timer, saved (inferred) */

int fire_serialize(Actor *actor, int mode, char *buffer);   /* 0x1b0f58 */


/* The rest of the fire's record, from fire_update's disassembly (verified use; roles inferred). */
#define FIRE_TRIGGER_A(a)     ACTOR_FIELD(a, int, 0x17c)     /* the fire burns while trigger A is set (trigger_get), B is set and C is clear */
#define FIRE_TRIGGER_B(a)     ACTOR_FIELD(a, int, 0x180)
#define FIRE_TRIGGER_C(a)     ACTOR_FIELD(a, int, 0x184)
#define FIRE_ALARM_RADIUS(a)  ACTOR_FIELD(a, float, 0x188)   /* creatures this near are sent message 0x4d once, with the radius */
#define FIRE_HEAT_RADIUS(a)   ACTOR_FIELD(a, float, 0x18c)   /* the radius that sets actors alight; 0 with no region = none */
#define FIRE_REGION(a)        ACTOR_FIELD(a, int, 0x190)     /* a region id, else 0: actors inside it burn instead of those in the radius */
#define FIRE_BURN_COUNT(a)    ACTOR_FIELD(a, int, 0x194)     /* the number of burn messages' worth sent per update at full strength */
#define FIRE_BURN_VALUE(a)    ACTOR_FIELD(a, int, 0x198)     /* second word of message 10's data */
#define FIRE_LIFETIME(a)      ACTOR_FIELD(a, float, 0x19c)   /* seconds the fire lives once lit; 0 = until its triggers end it */
#define FIRE_SPLINE(a)        ACTOR_FIELD(a, int, 0x1a0)     /* a path spline to travel along; 0 none */
#define FIRE_SPEED(a)         ACTOR_FIELD(a, float, 0x1a4)   /* travel speed along the spline, per second */
#define FIRE_CLASS_MASK(a)    ACTOR_FIELD(a, int, 0x1a8)     /* actor classes it burns: bits 0 to 2 as class_flags, bit 3 adds vermin (0x80) */
#define FIRE_RAMP_UP(a)       ACTOR_FIELD(a, float, 0x1ac)   /* seconds to build up to full strength */
#define FIRE_DURATION(a)      ACTOR_FIELD(a, float, 0x1b0)   /* seconds it burns (and ramps down) */
/* FIRE_RAMP (+0x1bc) holds the spline point index as a float (path_spline_nearest's result; verified). */
#define FIRE_REGION_CENTRE(a) ACTOR_FIELD(a, RwV3d, 0x1c8)   /* centre of the search when FIRE_REGION is set */
#define FIRE_REGION_RADIUS(a) ACTOR_FIELD(a, float, 0x1d8)

void fire_update(Actor *actor);   /* 0x1b0718 */
void fire_init(Actor *actor);   /* 0x1b0530 */
void fire_release(Actor *actor);   /* 0x1b0f50: does nothing */

#endif
