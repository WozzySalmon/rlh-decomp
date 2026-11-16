/* actor_scale_to_size 0x1912d0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the record
 * reached through one pointer, a float local for the product, `__builtin_fabsf` (an asm abs is never put in a
 * call's delay slot), the epsilon in a register variable pinned to a1, and the near-1 test as `dpcmp(...) > 0`).
 * sets the actor's model scale to `scale` (times its model group's scale unless a2 is nonzero), then re-measures
 * its box; nothing for an actor with no animation or model, or a scale under 1e-6. A scale within 1e-6 of 1.0 is
 * stored as 0, no scaling (verified). */
#include "creature.h"
#include "system.h"
#include "spline.h"

void actor_scale_to_size(float scale, Actor *actor, int a2)
{
    AnimState *anim;
    double d;
    ModelRecord *rec;
    float m;
    register double eps asm("$5");   /* nudge: the original loads the epsilon into a1 at each use */

    if (actor == 0)
        return;
    anim = actor->anim;
    if (anim == 0)
        return;
    if (actor->model == 0)
        return;
    d = fptodp(scale);
    eps = 1e-6;
    if (dpcmp(d, eps) < 0)
        return;
    rec = &model_records[anim->group];
    if (a2 == 0)
        scale = m = rec->scale * scale;
    d = fptodp(__builtin_fabsf(scale - 1.0f));
    eps = 1e-6;
    if (dpcmp(d, eps) > 0)
        actor->model_scale = scale;
    else
        actor->model_scale = 0;
    actor_size_from_model(actor);
}
