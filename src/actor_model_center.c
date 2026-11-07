/* actor_model_center 0x194a18: the centre of the actor's model box: its
 * position plus the box centre (+0x120), minus it instead when the actor
 * is upside down (its matrix's up axis points down) (verified). */
#include "path.h"

void actor_model_center(Actor *actor, RwV3d *out)
{
    RwV3d *m, *pos;
    float *rows;
    RwV3d *c = &ACTOR_BOX_CENTRE(actor);

    m = actor->attach ? path_point_position(actor->attach) : (RwV3d *)ACTOR_MATRIX(actor);
    rows = (float *)m;   /* the matrix rows are 16 bytes apart: the up axis' y is the float at +0x14 (verified) */
    if (0.0f <= rows[5]) {
        pos = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
        out->x = pos->x + c->x;
        out->y = pos->y + c->y;
        out->z = pos->z + c->z;
    } else {
        pos = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
        out->x = pos->x - c->x;
        out->y = pos->y - c->y;
        out->z = pos->z - c->z;
    }
}
