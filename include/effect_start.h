/* effect_start.h: effect_start, apart from effect.h (which needs path.h's types) so that
 * headers that only call it can include it. */
#ifndef EFFECT_START_H
#define EFFECT_START_H
#include "rlh.h"
#include "actor.h"

int effect_start(Actor *actor, int id, RwV3d *position, int follow, float scale, int joint);   /* 0x17c480: returns a handle (verified: src/effect_start.c). The parameters in the order its callers set them (2026-11-21: the scale after the position and follow flag; every caller as before, weapon_muzzle_fx 4 words closer, and the 11 casts that spelled this order gone) */
#endif
