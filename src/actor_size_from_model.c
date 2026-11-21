/* actor_size_from_model 0x18cb40: UNCHECKED (match_check.py: NO MATCH, 77 words differ, ours 92 words, original
 * 93; the original copies the group's index product into two registers, ours keeps one; everything from the second
 * addu onwards matches
 * after that word). Writing the six fields straight into the actor gives the original's alternating $f0/$f1 copies, and reading
 * actor->anim->group in the scale block gives the original's second mult (verified in the instruction diff).
 * Copies the model group's box (size to +0x140.., centre to +0x120..) into the
 * actor, scales x, y, z of the size and x, z of the centre by model_scale / the group's scale when model_scale is
 * above 1e-6, then sets the bounding radius; if the actor has a collision body, tail-calls actor_body_shape
 * (verified). */
#include "actor.h"

void actor_size_from_model(Actor *actor)
{
    AnimState *anim = actor->anim;
    int group;

    if (anim && (group = anim->group) != 0) {
        int off = group * 192;
        int off2;
        ModelBox *box;
        RwV3d *size = (RwV3d *)&actor->box_size_x;
        RwV3d *centre = (RwV3d *)&actor->box_centre_x;
        RwV3d *src;

        off2 = off;
        box = (ModelBox *)((char *)model_boxes + off);
        src = (RwV3d *)((char *)model_boxes + off2 + 16);

        size->x = box->size.x;
        size->y = box->size.y;
        size->z = box->size.z;
        centre->x = src->x;
        centre->y = src->y;
        centre->z = src->z;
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
