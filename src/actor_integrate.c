/* actor_integrate 0x18d2a0: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since every record is
 * reached through a pointer local of its own (last_pos, the probe's position, velocity, the moved position), the
 * two position ternaries and the third one are separate variables, probe.y is a float local in $f20, the velocity
 * test is __builtin_fabsf plus a double compare, and the moved test is one same flag).
 * Moves an actor by its velocity (x 1/30 when flags & 0x40000000), flags it moved,
 * updates the actor grid when its position changed and finds its world section again (kind 0xb never; doors and
 * kind 0x36 only while door_state is -1). A velocity component under 1e-6 is zeroed.
 *
 * What the words needed (verified from the disassembly): every record is reached through a pointer local of its
 * own (last_pos, the probe's position, velocity, the moved position, last_pos again for the moved test). That is
 * what keeps the original's base registers (`addiu r,actor,224`, and the same for 240 and 144) with the first
 * member folded into the actor's own displacement, and its register roles. The two actor_target_position ternaries
 * are two separate variables, and the third one's else arm is the moved-position pointer itself. The "did not
 * move" test is one `same` flag (a0 = 0, then a0 = 1 when the three compare equal, then one bnel), not an ||
 * chain. probe.y is a float local ($f20, live across the path call, which is why the slot's store reads it back
 * from the register), the velocity test is `__builtin_fabsf` widened to a double (abs.s, then __extendsfdf2 and
 * the library compare against 1e-6; the 1/30 step's multiply runs before the position sum), and the two "did not
 * move" exits test the local kind where the moved exit re-reads actor->kind (a call may have changed it). */
#include "actor_update.h"
#include "path.h"
#include "system.h"

#define VELOCITY_MIN 1e-6    /* a double (verified: 0x3eb0c6f7a0b5ed8d) */
#define ACTOR_SLOW_STEP 0x40000000   /* velocity is per second: scale by 1/30 (inferred) */
#define KIND_DOOR 9
#define KIND_NO_SECTION 0xb
#define KIND_DOOR_LIKE 0x36
#define MODEL_NO_SECTION 0x288   /* a model that never looks up its section (verified use) */

void actor_integrate(Actor *actor)
{
    char *d = ACTOR_DATA(actor);
    RwV3d *p, probe, step, *lp, *lp2, *pp, *pq, *v;
    float *r;
    float y;
    int ok, kind, zeros, same;

    if (!(actor->flags2 & 0x40000)) {
        p = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
        lp = &actor->last_pos;
        lp->x = p->x;
        lp->y = p->y;
        lp->z = p->z;
    } else {
        actor->flags2 &= ~0x40000u;   /* the move has been read: forget it */
    }
    pq = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    probe.x = pq->x;
    y = pq->y;
    probe.y = y;
    probe.z = pq->z;
    r = actor->attach ? (float *)path_point_position(actor->attach) : (float *)&actor->right;
    probe.y = y + ((r[5] >= 0.0f) ? 1.0f : -1.0f);   /* a point one unit along the actor's up axis */

    kind = actor->kind;
    ok = 1;
    if (kind == KIND_DOOR || kind == KIND_DOOR_LIKE)
        if (OFS(d, int, 0x38) != -1)   /* door_state */
            ok = 0;
    if (actor->model == MODEL_NO_SECTION)
        ok = 0;

    zeros = 0;
    if ((double)__builtin_fabsf(actor->velocity.x) < VELOCITY_MIN) {
        actor->velocity.x = 0.0f;
        zeros = 1;
    }
    if ((double)__builtin_fabsf(actor->velocity.y) < VELOCITY_MIN) {
        actor->velocity.y = 0.0f;
        zeros++;
    }
    if ((double)__builtin_fabsf(actor->velocity.z) < VELOCITY_MIN) {
        actor->velocity.z = 0.0f;
        zeros++;
    }

    if (zeros == 3) {
        if (OFS(d, int, 4) != -1)   /* world_section */
            return;
        if (kind == KIND_NO_SECTION)
            return;
        if (ok)
            OFS(d, int, 4) = world_section_at_fn(&probe, -1);
    } else {
        if (actor->flags & ACTOR_SLOW_STEP) {
            RwV3d *v = &actor->velocity;
            pp = &actor->pos;
            step.y = v->y * 0.033333335f;
            step.x = v->x * 0.033333335f;
            step.z = v->z * 0.033333335f;
            pp->x = pp->x + step.x;
            actor->flags |= ACTOR_MOVED;
            pp->y = pp->y + step.y;
            pp->z = pp->z + step.z;
        } else {
            RwV3d *v = &actor->velocity;
            pp = &actor->pos;
            actor->flags |= ACTOR_MOVED;
            pp->x = pp->x + v->x;
            pp->y = pp->y + v->y;
            pp->z = pp->z + v->z;
        }
        pq = actor->attach ? actor_target_position(actor->attach) : pp;
        lp2 = &actor->last_pos;
        same = pq->x == lp2->x && pq->y == lp2->y && pq->z == lp2->z;
        if (!same) {
            actor_grid_move(&actor_grid, actor);
            if (actor->kind == KIND_NO_SECTION)
                return;
            if (ok)
                OFS(d, int, 4) = world_section_at_fn(&probe, OFS(d, int, 4));
        } else {
            if (OFS(d, int, 4) != -1)
                return;
            if (actor->kind == KIND_NO_SECTION)
                return;
            if (ok)
                OFS(d, int, 4) = world_section_at_fn(&probe, -1);
        }
    }
}
