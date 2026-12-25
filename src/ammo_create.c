/* ammo_create 0x14b6f8: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the case arms are
 * in the original's order (118, 129, 115, 116, 293, 113, 110, 114, 119 last) and a pointer alias to the record,
 * live across the memset, gives the default arm's store the original's register-held base (s1 = sp) and the
 * 352-byte frame).
 * Makes a projectile actor (kind 0x13) of `type` at
 * `position`. Builds a cleared 0xcc-byte record with the type and a model
 * code (110->115, 113->114, 114->122, 115->112, 116->123, 118->125,
 * 119->116, 129->127, 293->113, else 0) and hands it to actor_create. Type
 * 118 also sets the actor's +0x14 to 0.75. Returns the actor, 0 on failure. */
#include "actor_create.h"
#include "actor_kind.h"
#include "ammo.h"


Actor *ammo_create(int type, RwV3d *position, void *matrix)
{
    /* actor_create copies more than the 0xcc bytes of the record (up to +0xf0
     * and past: verified, the actor's words +0x238..+0x258), so the words after
     * it must be unwritten stack, as the original's are; hence the padding. */
    struct { AmmoRecord rec; char unknown_cc[0x34]; } frame;
    /* the same record through a pointer, so the default arm's store keeps its
     * address in a register across the memset, as the original's does */
    AmmoRecord *shape_p = &frame.rec;
    Actor *actor;
    float scale = 0.0f;

    memset(&frame.rec, 0, AMMO_RECORD_SIZE);
    frame.rec.type = type;
    switch (type) {
    case 118: frame.rec.model = 125; scale = 0.75f; break;
    case 129: frame.rec.model = 127; break;
    case 115: frame.rec.model = 112; break;
    case 116: frame.rec.model = 123; break;
    case 293: frame.rec.model = 113; break;
    case 113: frame.rec.model = 114; break;
    case 110: frame.rec.model = 115; break;
    case 114: frame.rec.model = 122; break;
    case 119: frame.rec.model = 116; break;
    default: shape_p->model = 0; break;
    }
    actor = actor_create(KIND_AMMO, type, position, matrix, &frame.rec, 0, 0);
    if (actor && 0.0f < scale)
        actor->model_scale = scale;
    return actor;
}
