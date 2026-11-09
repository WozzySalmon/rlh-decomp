/* actor_atomic_preinstance_cb 0x18e5c8: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Per-atomic callback of actor_draw_pass (the port's notes, verified): when the atomic's geometry has a nonzero
 * word at +0x14 (the vertex count; inferred) and exactly one morph target, calls RpAtomicInstance on the atomic
 * to build its draw data. Returns the atomic (verified). */
#include "actor_create.h"
#include "renderware.h"

RpAtomic *actor_atomic_preinstance_cb(RpAtomic *atomic)
{
    RpGeometry *geometry;

    geometry = atomic->geometry;
    if (geometry != 0 && *(int *)((char *)geometry + 0x14) != 0 && geometry->morph_count == 1)
        RpAtomicInstance(atomic);
    return atomic;
}
