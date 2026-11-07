/* body_pair_push_vector 0x1a3f60: tests two bodies for overlap by their shapes (actor field +0x110:
 * 1 an oriented box, 2 a cylinder, else a circle by the body radius) and, when they touch, gives the
 * horizontal direction a leaves b (out_push = x, 0, z) and the depth. Both heights must overlap.
 * Cylinder against box is the circle-against-rectangle test; box against box takes the best of two
 * circle tests and the eight corners tested against the other box (separating-axis style).
 * The cylinder-box case with the box first leaves the depth negated, even when nothing hit
 * (verified from the disassembly). Returns 1 on contact, else 0. */
#include "collision.h"
#include "camera_actor.h"

#define SHAPE_BOX 1          /* verified */
#define SHAPE_CYLINDER 2     /* verified (the role names are inferred) */

static float pick_abs(float v)
{
    return v < 0.0f ? -v : v;
}

/* The four corners of a box, relative to its centre, from the frame's x / z axes and the half sizes
 * (order: ++, -+, --, +-; verified). */
static void pair_box_corners(float c[4][2], float *ax, float *az, float hx, float hz)
{
    float sx0 = hx * ax[0], sx1 = hx * ax[2], nx0 = -hx * ax[0], nx1 = -hx * ax[2];
    float sz0 = hz * az[0], sz1 = hz * az[2], nz0 = -hz * az[0], nz1 = -hz * az[2];

    c[0][0] = sx0 + sz0; c[0][1] = sx1 + sz1;
    c[1][0] = nx0 + sz0; c[1][1] = nx1 + sz1;
    c[2][0] = nx0 + nz0; c[2][1] = nx1 + nz1;
    c[3][0] = sx0 + nz0; c[3][1] = sx1 + nz1;
}

/* A point (world x, z) against a box (centre, axes, half sizes): its penetration depth and the push
 * out along the nearer axis, or 0 when outside. */
static int point_in_box(float px, float pz, float cx, float cz, float *ux, float *uz,
                        float hx, float hz, float push[2], float *depth)
{
    float dx = px - cx, dz = pz - cz;
    float p1 = dx * ux[0] + dz * ux[1];
    float a1 = pick_abs(p1);
    float p2, a2, pen1, pen2, s;

    if (hx < a1)
        return 0;
    p2 = dx * uz[0] + dz * uz[1];
    a2 = pick_abs(p2);
    if (hz < a2)
        return 0;
    pen1 = hx - a1;
    pen2 = hz - a2;
    if (pen2 < pen1) {
        s = (0.0f <= p2) ? 1.0f : -1.0f;
        push[0] = -s * uz[0];
        push[1] = -s * uz[1];
        *depth = pen2;
    } else {
        s = (0.0f <= p1) ? 1.0f : -1.0f;
        push[0] = -s * ux[0];
        push[1] = -s * ux[1];
        *depth = pen1;
    }
    return 1;
}

int body_pair_push_vector(Body *a, Body *b, float *out_push, float *out_depth)
{
    float ra, rb;
    int shape_a, shape_b;
    Actor *actor_a = a->actor, *actor_b = b->actor;

    ra = body_radius(actor_a);
    rb = body_radius(actor_b);
    shape_a = actor_a->field_110;
    shape_b = actor_b->field_110;

    if (shape_a == SHAPE_CYLINDER && shape_b == SHAPE_BOX) {
        XzPoint circle, rect, axis_x, axis_z, half, push;
        float *m = (float *)b->frame;

        if (a->pos.y + a->step < b->pos.y)
            return 0;
        if (b->pos.y + b->size.y < a->pos.y)
            return 0;
        circle.x = a->pos.x; circle.z = a->pos.z;
        rect.x = b->pos.x; rect.z = b->pos.z;
        axis_x.x = m[0]; axis_x.z = m[2];
        axis_z.x = m[8]; axis_z.z = m[10];
        half.x = b->size.x * 0.5f; half.z = b->size.z * 0.5f;
        if (collision_circle_oriented_rect_push(&circle, &rect, &axis_x, &axis_z, &half, &push, out_depth, ra) != 1)
            return 0;
        out_push[0] = push.x;
        out_push[2] = push.z;
        out_push[1] = 0.0f;
        return 1;
    }
    if (shape_a == SHAPE_BOX && shape_b == SHAPE_CYLINDER) {
        XzPoint circle, rect, axis_x, axis_z, half, push;
        float *m = (float *)a->frame;
        int hit = 0;

        if (!(b->pos.y + b->step < a->pos.y) && !(a->pos.y + a->size.y < b->pos.y)) {
            circle.x = b->pos.x; circle.z = b->pos.z;
            rect.x = a->pos.x; rect.z = a->pos.z;
            axis_x.x = m[0]; axis_x.z = m[2];
            axis_z.x = m[8]; axis_z.z = m[10];
            half.x = a->size.x * 0.5f; half.z = a->size.z * 0.5f;
            if (collision_circle_oriented_rect_push(&circle, &rect, &axis_x, &axis_z, &half, &push, out_depth, rb) == 1) {
                out_push[0] = push.x;
                out_push[2] = push.z;
                out_push[1] = 0.0f;
                hit = 1;
            }
        }
        *out_depth = -*out_depth;
        return hit;
    }
    if (shape_a == SHAPE_BOX && shape_b == SHAPE_BOX) {
        float *ma = (float *)a->frame, *mb = (float *)b->frame;
        float axa[2], aza[2], axb[2], azb[2];
        float hxa, hza, hxb, hzb;
        XzPoint pos_a, pos_b, ha, hb, push;
        XzPoint ax_a, az_a, ax_b, az_b;
        float ca[4][2], cb[4][2];
        float best = -1000.0f, best_x = 0.0f, best_z = 0.0f;
        float depth, p[2], min_a, min_b;
        int i;

        if (a->pos.y + a->size.y < b->pos.y)
            return 0;
        if (b->pos.y + b->size.y < a->pos.y)
            return 0;
        axa[0] = ma[0]; axa[1] = ma[2];
        aza[0] = ma[8]; aza[1] = ma[10];
        axb[0] = mb[0]; axb[1] = mb[2];
        azb[0] = mb[8]; azb[1] = mb[10];
        hxa = a->size.x * 0.5f; hza = a->size.z * 0.5f;
        hxb = b->size.x * 0.5f; hzb = b->size.z * 0.5f;
        pos_a.x = a->pos.x; pos_a.z = a->pos.z;
        pos_b.x = b->pos.x; pos_b.z = b->pos.z;
        ha.x = hxa; ha.z = hza;
        hb.x = hxb; hb.z = hzb;
        ax_a.x = axa[0]; ax_a.z = axa[1]; az_a.x = aza[0]; az_a.z = aza[1];
        ax_b.x = axb[0]; ax_b.z = axb[1]; az_b.x = azb[0]; az_b.z = azb[1];
        pair_box_corners(ca, ma, ma + 8, hxa, hza);
        pair_box_corners(cb, mb, mb + 8, hxb, hzb);

        min_a = hxa < hza ? hxa : hza;
        if (collision_circle_oriented_rect_push(&pos_a, &pos_b, &ax_b, &az_b, &hb, &push, &depth, min_a)) {
            best = depth;
            best_x = push.x;
            best_z = push.z;
        }
        min_b = hxb < hzb ? hxb : hzb;
        if (collision_circle_oriented_rect_push(&pos_b, &pos_a, &ax_a, &az_a, &ha, &push, &depth, min_b)) {
            if (best < depth) {
                best = depth;
                best_x = -push.x;
                best_z = -push.z;
            }
        }
        for (i = 0; i < 4; i++) {
            if (point_in_box(ca[i][0] + pos_a.x, ca[i][1] + pos_a.z, pos_b.x, pos_b.z, axb, azb, hxb, hzb, p, &depth)
                && best < depth) {
                best = depth;
                best_x = p[0];
                best_z = p[1];
            }
            if (point_in_box(cb[i][0] + pos_b.x, cb[i][1] + pos_b.z, pos_a.x, pos_a.z, axa, aza, hxa, hza, p, &depth)
                && best < depth) {
                best = depth;
                best_x = -p[0];
                best_z = -p[1];
            }
        }
        if (0.0f < best) {
            *out_depth = best;
            out_push[0] = best_x;
            out_push[2] = best_z;
            out_push[1] = 0.0f;
            return 1;
        }
        return 0;
    }
    /* any other pair: two circles at the bodies' radii */
    {
        float sum, dx, dz, d2, dist;

        if (a->pos.y + a->step < b->pos.y)
            return 0;
        if (b->pos.y + b->step < a->pos.y)
            return 0;
        sum = ra + rb;
        dx = b->pos.x - a->pos.x;
        if (sum < pick_abs(dx))
            return 0;
        dz = b->pos.z - a->pos.z;
        if (pick_abs(dz) > sum)
            return 0;
        d2 = dx * dx + dz * dz;
        if (sum * sum < d2)
            return 0;
        if (d2 < 1e-05f)
            return 0;
        dist = vu0_sqrt(d2);
        *out_depth = sum - dist;
        out_push[2] = dz / dist;
        out_push[0] = dx / dist;
        out_push[1] = 0.0f;
        return 1;
    }
}
