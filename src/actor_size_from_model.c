/* actor_size_from_model 0x18cb40: byte for byte the original's (match_check.py: MATCH, 2026-11-22 ).
 * Writing the six fields straight into the actor gives the original's alternating $f0/$f1 copies, and reading
 * actor->anim->group in the scale block gives the original's second mult (verified in the instruction diff).
 * Copies the model group's box (size to +0x140.., centre to +0x120..) into the
 * actor, scales x, y, z of the size and x, z of the centre by model_scale / the group's scale when model_scale is
 * above 1e-6, then sets the bounding radius; if the actor has a collision body, tail-calls actor_body_shape
 * (verified). */
#include "actor.h"

static __inline__ void v3_copy(RwV3d *d, RwV3d *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

void actor_size_from_model(Actor *actor)
{
    AnimState *anim = actor->anim;
    int group;

    if (anim && (group = anim->group) != 0) {
        RwV3d *size = (RwV3d *)&actor->box_size_x;
        RwV3d *centre = (RwV3d *)&actor->box_centre_x;

        v3_copy(size, &model_boxes[group].size);
        v3_copy(centre, &model_boxes[group].centre);
        if ((double)actor->model_scale > 0.000001) {
            float ratio = actor->model_scale / model_boxes[actor->anim->group].scale;

            size->x *= ratio;
            size->y *= ratio;
            size->z *= ratio;
            actor->box_centre_x *= ratio;
            actor->box_centre_z *= ratio;
        }
        actor_bounding_radius(actor);
    } else {
        actor_bounding_radius(actor);
    }
    if (actor->body)
        actor_body_shape(actor);
}
