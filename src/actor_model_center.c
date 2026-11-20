/* actor_model_center 0x194a18: UNCHECKED (match_check.py: NO MATCH, 18 words differ, ours 61 words, original 61;
 * the position pointer is in v0 and the box centre is read off the actor where the original keeps the position in
 * v1 and reaches the centre through v0 (a pointer to the centre is 41 words off; the earlier, contorted form of
 * the forced match is 55); 2026-11-20: was a forced match, its register pin dropped by the owner's rule of
 * 2026-11-19). The forced match's notes: the position pointer is pinned to v1 (unpinned, GCC keeps the call's
 * result in v0 and branches around the else) and the matrix pointer m is reused for the box centre's address,
 * which gives the centre's x folded off the actor and v0 for its address.
 * The centre of the actor's model box: its
 * position plus the box centre (+0x120), minus it instead when the actor
 * is upside down (its matrix's up axis points down) (verified). */
#include "path.h"

void actor_model_center(Actor *actor, RwV3d *out)
{
    RwMatrix *m;
    RwV3d *pos;

    m = actor->attach ? (RwMatrix *)path_point_position(actor->attach) : (RwMatrix *)ACTOR_MATRIX(actor);
    if (0.0f <= m->up.y) {
        pos = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
        out->x = pos->x + ACTOR_BOX_CENTRE(actor).x;
        out->y = pos->y + ACTOR_BOX_CENTRE(actor).y;
        out->z = pos->z + ACTOR_BOX_CENTRE(actor).z;
    } else {
        pos = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
        out->x = pos->x - ACTOR_BOX_CENTRE(actor).x;
        out->y = pos->y - ACTOR_BOX_CENTRE(actor).y;
        out->z = pos->z - ACTOR_BOX_CENTRE(actor).z;
    }
}
