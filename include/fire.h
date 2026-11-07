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

#endif
