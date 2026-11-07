/* actor_scale_to_size 0x1912d0: sets the actor's model scale to `scale` (times its model group's scale unless a2 is nonzero), then re-measures its box; nothing for an actor with no animation or model, or a scale under 1e-6. A scale within 1e-6 of 1.0 is stored as 0 (none) (verified). */
#include "creature.h"
#include "system.h"
#include "spline.h"

void actor_scale_to_size(float scale, Actor *actor, int a2)
{
    if (actor == 0)
        return;
    if (actor->anim == 0)
        return;
    if (actor->model == 0)
        return;
    if (dpcmp(fptodp(scale), 1e-6) < 0)
        return;
    if (a2 == 0)
        scale = model_records[actor->anim->group].scale * scale;
    if (dpcmp(fptodp(fpu_abs(scale - 1.0f)), 1e-6) <= 0)
        actor->model_scale = 0;
    else
        actor->model_scale = scale;
    actor_size_from_model(actor);
}
