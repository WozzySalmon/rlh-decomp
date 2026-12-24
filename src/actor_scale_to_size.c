/* actor_scale_to_size 0x1912d0: byte for byte the original's (match_check.py: MATCH, 2026-11-20, since the epsilon
 * and the absolute difference share one double local, so each 1e-6 immediate is built in a1 at its call, and the
 * product keeps its float local).
 * The forced match's
 * notes: the record reached through one pointer, a float local for the product, `__builtin_fabsf` (an asm abs is
 * never put in a call's delay slot), and the near-1 test as `dpcmp(...) > 0`. The epsilon and the absolute
 * difference now share one double local, so each 1e-6 immediate is built at its own call.
 * sets the actor's model scale to `scale` (times its model group's scale unless a2 is nonzero), then re-measures
 * its box; nothing for an actor with no animation or model, or a scale under 1e-6. A scale within 1e-6 of 1.0 is
 * stored as 0, no scaling (verified). */
#include "creature.h"
#include "system.h"
#include "spline.h"

void actor_scale_to_size(Actor *actor, int a2, float scale)
{
    AnimState *anim;
    ModelRecord *rec;
    float m;
    double d;

    if (actor == 0)
        return;
    anim = actor->anim;
    if (anim == 0)
        return;
    if (actor->model == 0)
        return;
    d = 1e-6;
    if (dpcmp(fptodp(scale), d) < 0)
        return;
    rec = &model_records[anim->group];
    if (a2 == 0) {
        m = rec->scale * scale;
        scale = m;
    }
    d = fptodp(__builtin_fabsf(scale - 1.0f));
    if (dpcmp(d, 1e-6) > 0)
        actor->model_scale = scale;
    else
        actor->model_scale = 0;
    actor_size_from_model(actor);
}
