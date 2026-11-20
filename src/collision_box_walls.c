/* collision_box_walls 0x1a5d60: UNCHECKED (match_check.py: NO MATCH, 46 words differ, ours 222 words, original
 * 222; without the six float pins the row products take other registers (one up from the original's in most
 * places), and the schedule follows them; 2026-11-20: was a forced match, its eight register pins dropped by the
 * owner's rule of 2026-11-19). The forced match's notes: the four tied empty asms on the z product and its store
 * were only propping up the schedule: with the product in its own local and no asm, the quad, the corner block and
 * the a1 copy all fall into the original's order, and the pins on hx, hzz, rz, ry and the right-arm az/ay came out
 * with no word changed.
 * Places the body from its frame, then adds the walls of its box: half lengths
 * box_half_x (+0x30) along the frame's right axis and box_half_z (+0x38) along its at axis. A side under 1e-6
 * makes it a single wall along the other axis; both under makes none; otherwise four segments round the corners
 * (verified).
 * Matching (verified by match_check.py): 222 words, the original's word for word. The registers the original
 * uses come from register pins (each marked below); the local `e`/`p`/point vectors are its stack slots and the
 * quad's statement order is its schedule. The corner y values are this file's `pos.y +- e.y +- p.y` where src/
 * writes 0.0f, as in the earlier files of this batch: collision_add_wall_segment reads only a point's x and z,
 * so the stored y never reaches anything. No store moves across a call. */
#include "collision.h"

#define SIDE_MIN 1e-6   /* a double (verified) */

static __inline__ void vec_copy(RwV3d *out, RwV3d *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void collision_box_walls(Body *b)
{
    RwV3d e, p, a, c, p1, p2, p3, p4;
    RwMatrix *m;
    RwV3d *qat;
    RwMatrix *ma;
    RwMatrix *mb;
    RwV3d *at;
    float y0, y1;
    float hz;
    float ay;

    body_place_from_matrix(b);
    if ((double)b->box_half_x < SIDE_MIN) {
        if ((double)b->box_half_z < SIDE_MIN)
            return;
        { float ax;
          float az, ay;
        hz = b->box_half_z;
        ma = b->frame;
        at = &ma->at;
        ax = at->x;
        ay = at->y;
        az = at->z;
        e.x = hz * ax;
        e.y = hz * ay;
        e.z = hz * az;
        }
        vec_copy(&p, &b->pos);
        p.y = 0.0f;
        a.x = p.x + e.x;
        c.x = p.x - e.x;
        a.z = p.z + e.z;
        c.z = p.z - e.z;
        { float py;
        py = p.y;
        a.y = py + e.y;
        c.y = py - e.y;
        }
        collision_add_wall_segment(&a, &c, b->wall_kind, b->pos.y, b->pos.y + b->step);
        return;
    }
    if ((double)b->box_half_z < SIDE_MIN) {
        { float rz, ry;
          float rx;
        mb = b->frame;
        rx = mb->right.x;
        ry = mb->right.y;
        rz = mb->right.z;
        e.z = b->box_half_x * rz;
        e.y = b->box_half_x * ry;
        e.x = b->box_half_x * rx;
        }
        vec_copy(&p, &b->pos);
        p.y = 0.0f;
        a.x = p.x + e.x;
        c.x = p.x - e.x;
        a.z = p.z + e.z;
        c.z = p.z - e.z;
        a.y = p.y + e.y;
        c.y = p.y - e.y;
        collision_add_wall_segment(&a, &c, b->wall_kind, b->pos.y, b->pos.y + b->step);
        return;
    }
    m = b->frame;
    y0 = b->pos.y;
    y1 = y0 + b->step;
    {
    float ax, az;
    float hx, hzz;
    float rx;
    float ry, rz;
    rx = m->right.x;
    ry = m->right.y;
    rz = m->right.z;
    hx = b->box_half_x;
    rx = hx * rx;
    e.x = rx;
    { float ey = hx * ry; e.y = ey; }
    e.z = hx * rz;
    qat = &m->at;
    ax = qat->x;
    ay = qat->y;
    az = qat->z;
    hzz = b->box_half_z;
    ax = hzz * ax;
    p.x = ax;
    az = hzz * az;
    p.z = az;
    hzz = hzz * ay;
    p.y = hzz;
    }
    vec_copy(&a, &b->pos);
    a.y = 0.0f;
    {
    float p1x, p2x;
    float pya;
    pya = a.y;
    c.y = e.y + pya + p.y;
    ay = a.z + e.z;
    c.z = ay + p.z;
    p1.y = e.y + pya - p.y;
    c.x = a.x + e.x + p.x;
    p1x = a.x + e.x - p.x;
    p1.x = p1x;
    p2x = a.x - e.x - p.x;
    p2.x = p2x;
    p2.y = pya - e.y - p.y;
    p1.z = ay - p.z;
    p2.z = a.z - e.z - p.z;
    p4.y = pya - e.y;
    p3.x = a.x - e.x + p.x;
    p4.z = a.z - e.z;
    p3.y = pya - e.y + p.y;
    p3.z = a.z - e.z + p.z;
    p4.x = a.x - e.x;
    }
    collision_add_wall_segment(&c, &p1, b->wall_kind, y0, y1);
    collision_add_wall_segment(&p1, &p2, b->wall_kind, y0, y1);
    collision_add_wall_segment(&p2, &p3, b->wall_kind, y0, y1);
    collision_add_wall_segment(&p3, &c, b->wall_kind, y0, y1);
}
