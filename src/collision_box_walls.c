/* collision_box_walls 0x1a5d60: places the body from its frame, then adds the walls of its box: half lengths
 * box_half_x (+0x30) along the frame's right axis and box_half_z (+0x38) along its at axis. A side under 1e-6
 * makes it a single wall along the other axis; both under makes none; otherwise four segments round the corners
 * (verified). */
#include "collision.h"

#define SIDE_MIN 1e-6   /* a double (verified) */

void collision_box_walls(Body *b)
{
    RwMatrix *m;
    RwV3d a, c;
    float ux, uz, wx, wz, y0, y1;
    int kind;

    body_place_from_matrix(b);
    if (!((double)b->box_half_x < SIDE_MIN)) {
        if ((double)b->box_half_z < SIDE_MIN) {
            m = b->frame;
            ux = b->box_half_x * m->right.x;
            uz = b->box_half_x * m->right.z;
            a.x = b->pos.x + ux;
            a.z = b->pos.z + uz;
            c.x = b->pos.x - ux;
            c.z = b->pos.z - uz;
            a.y = 0.0f + b->box_half_x * m->right.y;
            c.y = 0.0f - b->box_half_x * m->right.y;
            collision_add_wall_segment(&a, &c, b->wall_kind, b->pos.y, b->pos.y + b->step);
        } else {
            RwV3d p1, p2, p3, p4;
            float px_plus, px_minus, pz_plus, pz_minus;

            m = b->frame;
            ux = b->box_half_x * m->right.x;
            uz = b->box_half_x * m->right.z;
            wx = b->box_half_z * m->at.x;
            wz = b->box_half_z * m->at.z;
            px_plus = b->pos.x + ux;
            px_minus = b->pos.x - ux;
            pz_plus = b->pos.z + uz;
            pz_minus = b->pos.z - uz;
            y0 = b->pos.y;
            y1 = y0 + b->step;
            kind = b->wall_kind;
            p1.x = px_plus + wx;  p1.z = pz_plus + wz;
            p2.x = px_plus - wx;  p2.z = pz_plus - wz;
            p3.x = px_minus - wx; p3.z = pz_minus - wz;
            p4.x = px_minus + wx; p4.z = pz_minus + wz;
            p1.y = p2.y = p3.y = p4.y = 0.0f;
            collision_add_wall_segment(&p1, &p2, kind, y0, y1);
            collision_add_wall_segment(&p2, &p3, b->wall_kind, y0, y1);
            collision_add_wall_segment(&p3, &p4, b->wall_kind, y0, y1);
            collision_add_wall_segment(&p4, &p1, b->wall_kind, y0, y1);
        }
        return;
    }
    if ((double)b->box_half_z < SIDE_MIN)
        return;
    m = b->frame;
    wx = b->box_half_z * m->at.x;
    wz = b->box_half_z * m->at.z;
    a.x = b->pos.x + wx;
    a.z = b->pos.z + wz;
    c.x = b->pos.x - wx;
    c.z = b->pos.z - wz;
    a.y = 0.0f + b->box_half_z * m->at.y;
    c.y = 0.0f - b->box_half_z * m->at.y;
    collision_add_wall_segment(&a, &c, b->wall_kind, b->pos.y, b->pos.y + b->step);
}
