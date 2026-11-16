/* actor_move_fire 0x102008: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since the kind record
 * is one base (ACTOR_DATA) for both actors, the position copies member by member, the matrix copy goes through an
 * 8-aligned twin of RwMatrix (ld/sd), the probe's y is a float local (lives in $f20 across the call), and the skip
 * test is ok = 1; if (kind 9 or 0x36) { if (decl != -1) ok = 0; }).
 * The actor mover fires: moves the actor named
 * by actor +0x1a0 to this entity's position (message 0x2e) and matrix
 * (0x2f), puts it in this entity's world section (or finds the section
 * from a point just above/below it when this one has none), clears its
 * flag 8 and syncs this entity's body. */
#include "scriptent.h"
#include "actor_kind.h"
#include "system.h"
#include "screen.h"

/* The same 64 bytes as a RwMatrix, 8-aligned, so the copy is ld/sd pairs as in the original. */
typedef struct MoveFireMatrix {
    long align8[0];
    RwMatrix matrix;
} MoveFireMatrix;

void actor_move_fire(Actor *actor)
{
    char *d = ACTOR_DATA(actor);
    Actor *target = actor_by_decl_index(OFS(d, int, 0x38));
    RwV3d pos;
    MoveFireMatrix matrix;
    RwV3d probe;
    RwV3d *p;
    MoveFireMatrix *m;
    float *r;
    float y;
    int ok;
    char *td;

    p = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    pos.x = p->x;
    pos.y = p->y;
    pos.z = p->z;
    m = actor->attach ? (MoveFireMatrix *)path_point_position(actor->attach) : (MoveFireMatrix *)&actor->right;
    matrix = *m;
    td = ACTOR_DATA(target);
    actor_send_message(target, actor, 0x2e, (int)&pos, 0);
    actor_send_message(target, actor, 0x2f, (int)&matrix, 0);
    actor_grid_move(&actor_grid, target);

    if (OFS(d, int, 4) != -1) {
        OFS(td, int, 4) = OFS(d, int, 4);
    } else if (ACTOR_KIND(actor) != KIND_CAMERA) {
        p = target->attach ? actor_target_position(target->attach) : &target->pos;
        probe.x = p->x;
        y = p->y;
        probe.y = y;
        probe.z = p->z;
        r = target->attach ? (float *)path_point_position(target->attach) : (float *)&target->right;
        probe.y = y + ((r[5] >= 0.0f) ? 1.0f : -1.0f);   /* a point one unit along the target's up axis */
        ok = 1;
        if (ACTOR_KIND(target) == KIND_DOOR || ACTOR_KIND(target) == KIND_IRIS_DOOR)
            if (OFS(td, int, 0x38) != -1)
                ok = 0;
        if (ok)
            OFS(td, int, 4) = world_section_at_fn(&probe, OFS(td, int, 4));
    }
    target->flags2 &= ~8u;
    body_sync_to_actor(actor);
    debug_printf("Moving actor %d\n", OFS(d, int, 0x38));
}
