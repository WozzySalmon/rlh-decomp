/* actor_size_from_model 0x18cb40: copies the model group's box (size to +0x140.., centre to +0x120..) into the
 * actor, scales x, y, z of the size and x, z of the centre by model_scale / the group's scale when model_scale is
 * above 1e-6, then sets the bounding radius; if the actor has a collision body, tail-calls actor_body_shape
 * (verified). */
#include "actor.h"

void actor_size_from_model(Actor *actor)
{
    AnimState *anim = actor->anim;

    if (anim && anim->group) {
        ModelBox *box = &model_boxes[anim->group];

        actor->box_size_x = box->size.x;
        actor->height = box->size.y;
        actor->box_size_z = box->size.z;
        actor->box_centre_x = box->centre.x;
        actor->field_124 = box->centre.y;
        actor->box_centre_z = box->centre.z;
        if ((double)actor->model_scale > 0.000001) {
            float ratio = actor->model_scale / box->scale;

            actor->box_size_x *= ratio;
            actor->height *= ratio;
            actor->box_size_z *= ratio;
            actor->box_centre_x *= ratio;
            actor->box_centre_z *= ratio;
        }
    }
    actor_bounding_radius(actor);
    if (actor->body)
        actor_body_shape(actor);
}
