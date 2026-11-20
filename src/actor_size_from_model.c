/* actor_size_from_model 0x18cb40: UNCHECKED (match_check.py: NO MATCH, 84 words differ, ours 86 words, original
 * 93; without the pins the model group's index and offset take other registers, and the box table's base is built
 * in v0 where the original uses a0 (one word shorter); the volatile casts, which went too, held some loads and
 * stores in the original's order; 2026-11-20: was a forced match, its three register pins and empty asm and a
 * volatile cast dropped by the owner's rule of 2026-11-19). The forced match's notes: the group pinned to $3
 * gives
 * mult v0,v1,192 with the index product copied for the centre's base, the six copies go through two named temps
 * ($f0, $f1), and the scale block rereads the group through a volatile view.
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
        float t0;
        float t1;

        off2 = off;
        box = (ModelBox *)((char *)model_boxes + off);
        src = (RwV3d *)((char *)model_boxes + off2 + 16);

        t0 = box->size.x;
        size->x = t0;
        t1 = box->size.y;
        size->y = t1;
        t0 = box->size.z;
        size->z = t0;
        t1 = src->x;
        centre->x = t1;
        t0 = src->y;
        centre->y = t0;
        t1 = src->z;
        centre->z = t1;
        if ((double)actor->model_scale > 0.000001) {
            float ratio = actor->model_scale / model_boxes[((AnimState *)anim)->group].scale;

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
