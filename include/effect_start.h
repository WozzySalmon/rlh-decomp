/* effect_start.h: effect_start, apart from effect.h (which needs path.h's types) so that
 * headers that only call it can include it. */
#ifndef EFFECT_START_H
#define EFFECT_START_H
#include "rlh.h"
#include "actor.h"

int effect_start(Actor *actor, int id, float scale, RwV3d *position, int follow, int joint);   /* 0x17c480: returns a handle (verified: src/effect_start.c) */
#endif
