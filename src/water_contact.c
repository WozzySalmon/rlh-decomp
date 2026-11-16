/* water_contact 0x1e5f88: an actor touches the water. Works out how far the actor moved this update (VU0 distance
 * from its previous position to its body position) and, when over 0.01, ripples the grid and plays the contact
 * sound. For a cylinder grid it pushes the actor back out to the cylinder's radius; for a plane it pushes it back
 * to the surface along the bounce direction. Both send message 0x39 (read back a float) and, past a limit, message
 * 10 (a hit) to the actor. */
#include "water.h"
#include "actor_kind.h"
#include "collision.h"

static RwV3d *position_of(Actor *a)
{
    if (a->attach)
        return actor_target_position(a->attach);
    return &a->pos;
}

/* The anchor the original reads for a player pushed by a moving plane: actor +0x80 when free, else the attach target's +0x20 (verified). */
static RwV3d *anchor_of(Actor *a)
{
    if (a->attach)
        return (RwV3d *)((char *)path_point_position(a->attach) + 0x20);
    return &a->forward;
}

void water_contact(Actor *water, Actor *other)
{
    WaterData *w = WATER_DATA(water);
    WaterGrid *g;
    RwV3d delta;       /* sp+0: other's position relative to the water, +1 in y */
    RwV3d body_pos;    /* sp+16 */
    RwV3d moved;       /* sp+32 */
    RwV3d dir;         /* sp+48 */
    RwV3d to;          /* sp+64 */
    float reply[2];
    int msg[3];
    RwV3d *p;
    RwV3d *q;
    float dist;
    int grid;

    if (w->state == 2)
        return;
    if (w->contact_flag == 0 && other->kind == KIND_CREATURE)
        return;

    p = position_of(other);
    q = position_of(water);
    delta.x = p->x - q->x;
    delta.y = (p->y - q->y) + 1.0f;
    delta.z = p->z - q->z;
    body_offset_position(&body_pos, other);
    {
        RwV3d a = body_pos;
        RwV3d b = *(RwV3d *)((char *)other + 0xe0);
        dist = vu0_distance(&a, &b);
    }
    grid = w->grid;
    g = &water_grids[grid - 1];

    if (w->type == 0x5f) {
        if ((double)dist > 0.01) {
            water_add_ripple(grid, &delta, dist);
            actor_play_sound(w->contact_sound, water, 0, 0.0f, 0.0f, 0);
        }
        return;
    }

    if (g->shape == 1) {
        RwV3d *last = (RwV3d *)((char *)other + 0xe0);
        float offset, radius, radial;

        moved.x = last->x - body_pos.x;
        moved.y = last->y - body_pos.y;
        moved.z = last->z - body_pos.z;
        q = position_of(water);
        dir.x = body_pos.x - q->x;
        dir.y = body_pos.y - q->y;
        dir.z = body_pos.z - q->z;
        offset = g->offset;
        radius = ((float *)other->body)[0x50 / 4];
        radial = vu0_sqrt(dir.x * dir.x + dir.z * dir.z);
        if ((double)dist > 0.01) {
            water_add_ripple(grid, &delta, dist);
            actor_play_sound(w->contact_sound, water, 0, 0.0f, 0.0f, 0);
        }
        if ((double)radial > 1e-6 && radial < offset + radius) {
            float s = (offset + radius) / radial;
            to.x = last->x + moved.x * s;
            to.y = body_pos.y;
            to.z = last->z + moved.z * s;
            actor_move_body(other, last);   /* the original passes the last position, not `to` (verified: daddu a1,s6 at 0x1e6308, s6 = other+0xe0) */
            reply[0] = 0.0f;
            actor_send_message(other, water, MSG_MOVE_SPEED, (int)reply, 0);
            if (1.5f < reply[0]) {
                msg[0] = 0; msg[1] = 5; msg[2] = 0x446;
                actor_send_message(other, water, MSG_HIT, (int)msg, 0);
            }
        }
    } else {
        RwV3d *last = (RwV3d *)((char *)other + 0xe0);
        RwV3d nrm;     /* sp+32 again: the plane normal */
        float d_last, d_now, radius, adn, adl;

        nrm = g->normal;
        q = position_of(water);
        dir.x = q->x - body_pos.x;
        dir.y = q->y - body_pos.y;
        dir.z = q->z - body_pos.z;
        {
            float v[4] __attribute__((aligned(16)));
            v[0] = dir.x; v[1] = dir.y; v[2] = dir.z;
            __asm__ __volatile__(
                "lqc2 $vf5, %0\n\t"
                "vmul.xyz $vf4, $vf5, $vf5\n\t"
                "vaddy.x $vf4, $vf4, $vf4\n\t"
                "vaddz.x $vf4, $vf4, $vf4\n\t"
                "vrsqrt Q, $vf0w, $vf4x\n\t"
                "vwaitq\n\t"
                "vmulq.xyz $vf5, $vf5, Q\n\t"
                "vnop\n\t"
                "sqc2 $vf5, %0"
                : "+m"(v));
            dir.x = v[0]; dir.y = v[1]; dir.z = v[2];
        }
        d_last = water_plane_distance(last, &g->normal, g->offset);
        d_now = water_plane_distance(position_of(other), &g->normal, g->offset);
        radius = body_radius(other);
        if (other->kind == KIND_PLAYER && ACTOR_FIELD(other, int, 0x208) != 0) {
            float proj;
            if (nrm.x * dir.x + nrm.y * dir.y + nrm.z * dir.z < 0.0f) {
                nrm.x = -nrm.x; nrm.y = -nrm.y; nrm.z = -nrm.z;
            }
            proj = anchor_of(other)->x * nrm.x;
            proj = proj + anchor_of(other)->y * nrm.y;
            proj = proj + anchor_of(other)->z * nrm.z;
            if (0.0f < proj)
                radius = radius + proj;
        }
        if (w->type != 0x62) {
            if ((double)dist > 0.01) {
                double a = (double)d_now;
                if (a < 0.0)
                    a = 0.0 - a;
                if (a < (double)(radius + 0.1f)) {
                    water_add_ripple(grid, &delta, dist);
                    actor_play_sound(w->contact_sound, water, 0, 0.0f, 0.0f, 0);
                }
            }
        }
        adn = d_now < 0.0f ? -d_now : d_now;
        if (adn < radius) {
            float diff = d_last - d_now;
            if (diff < 0.0f)
                diff = -diff;
            if ((double)diff > 1e-6) {
                RwV3d w_vec, out, nrm2, vv;
                float t, u;
                w_vec.x = body_pos.x - last->x;
                w_vec.y = body_pos.y - last->y;
                w_vec.z = body_pos.z - last->z;
                adl = d_last < 0.0f ? -d_last : d_last;
                nrm2 = g->normal;
                vv = w_vec;
                t = (adl - radius) / (adl - adn);
                vec3_bounce_off_plane(&out, &nrm2, &vv, 1.0f);
                u = 1.0f - t;
                to.x = (last->x + w_vec.x * t) + out.x * u;
                to.y = body_pos.y;
                to.z = (last->z + w_vec.z * t) + out.z * u;
                actor_move_body(other, &to);
                reply[1] = 0.0f;
                actor_send_message(other, water, MSG_MOVE_SPEED, (int)&reply[1], 0);
                if (w->type != 0x62) {
                    msg[0] = 0; msg[1] = 5; msg[2] = 0x446;
                    actor_send_message(other, water, MSG_HIT, (int)msg, 0);
                }
            }
        }
    }
}
