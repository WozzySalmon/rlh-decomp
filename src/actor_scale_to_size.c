/* actor_scale_to_size 0x1912d0: UNCHECKED (match_check.py: NO MATCH, 64 words differ, ours 68 words, original 70;
 * the 1e-6 epsilon is kept in a stack slot across the calls where the original loads it into a1 at each use, which
 * makes the frame 16 bytes bigger and adds a saved register; the comparisons are now written as plain double
 * compares (GCC makes the same fptodp and dpcmp calls; the explicit calls are as far off); 2026-11-20: was a
 * forced match, its register pin dropped by the owner's rule of 2026-11-19). The forced match's notes: the record
 * reached through one pointer, a
 * float local for the product, `__builtin_fabsf` (an asm abs is never put in a call's delay slot), the epsilon in
 * a register variable pinned to a1, and the near-1 test as `dpcmp(...) > 0`.
 * sets the actor's model scale to `scale` (times its model group's scale unless a2 is nonzero), then re-measures
 * its box; nothing for an actor with no animation or model, or a scale under 1e-6. A scale within 1e-6 of 1.0 is
 * stored as 0, no scaling (verified). */
#include "creature.h"
#include "system.h"
#include "spline.h"

void actor_scale_to_size(float scale, Actor *actor, int a2)
{
    AnimState *anim;
    ModelRecord *rec;

    if (actor == 0)
        return;
    anim = actor->anim;
    if (anim == 0)
        return;
    if (actor->model == 0)
        return;
    if (scale < 1e-6)
        return;
    rec = &model_records[anim->group];
    if (a2 == 0)
        scale = rec->scale * scale;
    if (__builtin_fabsf(scale - 1.0f) > 1e-6)
        actor->model_scale = scale;
    else
        actor->model_scale = 0;
    actor_size_from_model(actor);
}
