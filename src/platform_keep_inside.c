/* platform_keep_inside 0x1ce978: for a rider of a travelling platform, tests whether its circle is inside the platform's footprint (shrunk by the margins for a rider, grown by its radius for a non-rider) and, when that changes, writes to *out where to put it back (inferred role; verified flow). Returns 1 when *out is set. */
#include "platform.h"
#include "body.h"
#include "maths.h"

int platform_keep_inside(Actor *rider, void *frame, RwV3d *centre, RwV3d *size, int was_rider, RwV3d *out, float margin_x, float margin_z)
{
    RwV3d d, local;
    RwV3d *p;
    float radius, hx, hz, lx, lz, ax, az;
    int inside;

    p = rider->attach ? actor_target_position(rider->attach) : &rider->pos;
    d.x = p->x - centre->x;
    d.y = p->y - centre->y;
    d.z = p->z - centre->z;
    radius = ((Body *)rider->body)->radius;
    hx = size->x * 0.5f;
    hz = size->z * 0.5f;

    if (!was_rider) {
        float lift = rider->height;

        p = rider->attach ? actor_target_position(rider->attach) : &rider->pos;
        local.x = p->x;
        local.y = p->y;
        local.z = p->z;
        if (local.y + lift < centre->y)
            return 0;
        if (centre->y + size->y < local.y)
            return 0;
    }
    vec3_mul_matrix_transposed(&d, frame, &local);
    lx = local.x;
    lz = local.z;
    ax = lx < 0.0f ? -lx : lx;
    az = lz < 0.0f ? -lz : lz;

    inside = 0;
    if (was_rider) {
        if (ax < (hx - margin_x) - radius && az < (hz - margin_z) - radius)
            inside = 1;
    } else {
        if (ax < hx + radius && az < hz + radius)
            inside = 1;
    }
    if (inside == was_rider)
        return 0;

    if (!was_rider) {
        float dy = local.y - centre->y;

        if (rider->kind == 7 && !(rider->flags2 & 8) && (dy < 0.0f ? -dy : dy) > 0.5f) {
            actor_delete(rider);
            return 0;
        }
        if (az < ax) {
            if (lx > 0.0f && lx - radius < hx)
                local.x = hx + radius;
            else if (lx < 0.0f && lx + radius > -hx)
                local.x = -hx - radius;
        } else {
            if (lz > 0.0f && lz - radius < hz)
                local.z = hz + radius;
            else if (lz < 0.0f && lz + radius > -hz)
                local.z = -hz - radius;
        }
    } else {
        if (hx < lx + radius + margin_x)
            local.x = (hx - radius) - margin_x;
        else if ((lx - radius) - margin_x < -hx)
            local.x = -hx + radius + margin_x;
        if (hz < lz + radius + margin_z)
            local.z = (hz - radius) - margin_z;
        else if ((lz - radius) - margin_z < -hz)
            local.z = -hz + radius + margin_z;
    }
    vec3_transform_many(frame, (float *)&d, (float *)&local, 1);
    out->x = d.x + centre->x;
    out->y = d.y + centre->y;
    out->z = d.z + centre->z;
    return 1;
}
