/* platform_keep_inside 0x1ce978: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since the d
 * vector is built from six float locals read before they are subtracted (the rider's point px, py, pz, then the
 * platform's cx, cy, cz), so the join block loads the point's z in both arms and all six floats before the
 * subtracts as the original does, the rider arm comes first in both the margins test (one value built by && in
 * each arm) and the placement block, the two height tests are one || guard so their return 0 joins the inside
 * test's return 0 in one block, the magnitudes are __builtin_fabsf (a plain abs.s the scheduler puts in a branch
 * delay slot), and the moved position goes through a local, then to out field by field (the same three stores
 * twice)).
 * For a rider of a travelling platform, tests
 * whether its circle is inside the platform's footprint (shrunk by the margins
 * for a rider, grown by its radius for a non-rider) and, when that changes,
 * writes to *out where to put it back (inferred role; verified flow). Returns 1
 * when *out is set. */
#include "platform.h"
#include "actor_kind.h"
#include "body.h"
#include "maths.h"

int platform_keep_inside(Actor *rider, void *frame, RwV3d *centre, RwV3d *size, int was_rider, RwV3d *out, float margin_x, float margin_z)
{
    RwV3d d, local, moved;
    RwV3d *p;
    float radius, hx, hz;
    int inside;

    if (rider->attach)
        p = actor_target_position(rider->attach);
    else
        p = &rider->pos;
    {
        /* The six floats are read before they are subtracted, in the original's
         * order (the rider's point, then the platform's), so the join block loads
         * the point's z in both arms and all six before the subtracts. */
        float px = p->x, py = p->y, pz = p->z;
        float cx = centre->x, cy = centre->y, cz = centre->z;

        d.x = px - cx;
        d.y = py - cy;
        d.z = pz - cz;
    }
    radius = ((Body *)rider->body)->radius;
    hx = size->x * 0.5f;
    hz = size->z * 0.5f;

    if (!was_rider) {
        float lift = rider->height;

        if (rider->attach)
            p = actor_target_position(rider->attach);
        else
            p = &rider->pos;
        local.x = p->x;
        local.y = p->y;
        local.z = p->z;
        if (local.y + lift < centre->y || centre->y + size->y < local.y)
            return 0;
    }
    vec3_mul_matrix_transposed(&d, frame, &local);

    /* Both margins are tested in one value per arm: the original's two tests set
     * 0 on the first one's failure and 1 on the second's success. */
    if (was_rider)
        inside = __builtin_fabsf(local.x) < (hx - margin_x) - radius && __builtin_fabsf(local.z) < (hz - margin_z) - radius;
    else
        inside = __builtin_fabsf(local.x) < hx + radius && __builtin_fabsf(local.z) < hz + radius;
    if (inside == was_rider)
        return 0;

    if (was_rider) {
        if (hx < local.x + radius + margin_x)
            local.x = (hx - radius) - margin_x;
        else if ((local.x - radius) - margin_x < -hx)
            local.x = -hx + radius + margin_x;
        if (hz < local.z + radius + margin_z)
            local.z = (hz - radius) - margin_z;
        else if ((local.z - radius) - margin_z < -hz)
            local.z = -hz + radius + margin_z;
    } else {
        if (rider->kind == KIND_CREATURE && !(rider->flags2 & 8) && __builtin_fabsf(local.y - centre->y) > 0.5f) {
            actor_delete(rider);
            return 0;
        }
        if (__builtin_fabsf(local.z) < __builtin_fabsf(local.x)) {
            if (local.x > 0.0f && local.x - radius < hx)
                local.x = hx + radius;
            else if (local.x < 0.0f && local.x + radius > -hx)
                local.x = -hx - radius;
        } else {
            if (local.z > 0.0f && local.z - radius < hz)
                local.z = hz + radius;
            else if (local.z < 0.0f && local.z + radius > -hz)
                local.z = -hz - radius;
        }
    }
    vec3_transform_many(frame, (float *)&d, (float *)&local, 1);
    /* The original computes the moved position into a local and then copies it to
     * out field by field (it stores the same three values twice). */
    moved.x = d.x + centre->x;
    moved.y = d.y + centre->y;
    moved.z = d.z + centre->z;
    out->x = moved.x;
    out->y = moved.y;
    out->z = moved.z;
    return 1;
}
