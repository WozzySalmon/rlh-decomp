/* actor_model_center 0x194a18: byte for byte the original's (match_check.py: MATCH, 2026-11-21, since the two
 * arms copy the position and box centre through their own static inline helpers, which gives the original's
 * address bases and register copies without a pin).
 * The centre of the actor's model box: its
 * position plus the box centre (+0x120), minus it instead when the actor
 * is upside down (its matrix's up axis points down) (verified).
 * Each arm copies the position and the box centre through its own inline helper (verified: the
 * two copies compile to the original's separate address bases and register copies). */
#include "path.h"

static __inline__ void centre_add(RwV3d *pos, Actor *actor, RwV3d *out)
{
    RwV3d *centre = &ACTOR_BOX_CENTRE(actor);

    out->x = pos->x + centre->x;
    out->y = pos->y + centre->y;
    out->z = pos->z + centre->z;
}

static __inline__ void centre_sub(RwV3d *pos, Actor *actor, RwV3d *out)
{
    RwV3d *centre = &ACTOR_BOX_CENTRE(actor);

    out->x = pos->x - centre->x;
    out->y = pos->y - centre->y;
    out->z = pos->z - centre->z;
}

void actor_model_center(Actor *actor, RwV3d *out)
{
    RwMatrix *m;
    RwV3d *pos;

    m = actor->attach ? (RwMatrix *)path_point_position(actor->attach) : (RwMatrix *)ACTOR_MATRIX(actor);
    if (0.0f <= m->up.y) {
        pos = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
        centre_add(pos, actor, out);
    } else {
        pos = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
        centre_sub(pos, actor, out);
    }
}
