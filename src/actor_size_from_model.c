/* actor_size_from_model 0x18cb40: byte for byte the original's (match_check.py: MATCH, 2026-11-16, since the group
 * pinned to $3 gives mult v0,v1,192 with the index product copied for the centre's base, the six copies go through
 * two named temps ($f0, $f1), and the scale block rereads the group through a volatile view).
 * Copies the model group's box (size to +0x140.., centre to +0x120..) into the
 * actor, scales x, y, z of the size and x, z of the centre by model_scale / the group's scale when model_scale is
 * above 1e-6, then sets the bounding radius; if the actor has a collision body, tail-calls actor_body_shape
 * (verified). */
#include "actor.h"

void actor_size_from_model(Actor *actor)
{
    AnimState *anim = actor->anim;
    /* nudge: the original keeps the group in $3 (one mult v0,v1,192 follows) */
    register int group asm("$3");

    if (anim && (group = anim->group) != 0) {
        int off = group * 192;
        /* nudge: the original copies the index product for the centre's base (daddu v1,v0,zero) */
        register int off2 asm("$3");
        ModelBox *box;
        RwV3d *size = (RwV3d *)&actor->box_size_x;
        RwV3d *centre = (RwV3d *)&actor->box_centre_x;
        RwV3d *src;
        float t0;
        /* nudge: the copies' second temp is $f1 in the original, the first takes $f0 */
        register float t1 asm("$f1");

        asm("" : "=r"(off2), "=r"(off) : "0"(off), "1"(off));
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
            float ratio = actor->model_scale / model_boxes[((volatile AnimState *)anim)->group].scale;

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
