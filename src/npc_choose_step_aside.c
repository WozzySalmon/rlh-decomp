/* npc_choose_step_aside 0x1327a8: byte for byte the original's (match_check.py: MATCH).
 * Picks a clear spot beside the character for it to step aside from `other` (Nick) and stores it as its move
 * target; returns nonzero when one was found. Tries to the side across the line between them (random side when
 * the other faces straight along it), then straight along that line. */
#include "npc.h"
#include "camera_actor.h"
#include "rand.h"

static __inline__ void vec3_scale(RwV3d *dst, float s, RwV3d *src)
{
    dst->x = s * src->x;
    dst->y = s * src->y;
    dst->z = s * src->z;
}

int npc_choose_step_aside(Actor *actor, Actor *other)
{
    RwV3d p, q, d, n, t, x, scratch0, scratch1, scratch2;
    float reach, side, dot;
    int found;

    copy_vec3(&p, actor_place(actor));
    copy_vec3(&q, actor_place(other));
    if (other->attach)
        copy_vec3(&d, (RwV3d *)((char *)path_point_position(other->attach) + 0x20));
    else
        copy_vec3(&d, &other->forward);

    /* Normalize the flat difference (p - q) in place in t on VU0, then build the perpendicular t = (n.z, 0, -n.x).
     * nudge: tying t with "=m"/"0" keeps the normalize buffer in t's own slot and v0 as the base pointer. */
    {
        float *pa = (float *)&t;

        n.x = p.x - q.x;
        n.y = 0.0f;
        n.z = p.z - q.z;
        pa[0] = n.x;
        pa[1] = n.y;
        pa[2] = n.z;
        __asm__ __volatile__(
            "lqc2 $vf5, 0(%2)\n\t"
            "vmul.xyz $vf4, $vf5, $vf5\n\t"
            "vaddy.x $vf4, $vf4, $vf4\n\t"
            "vaddz.x $vf4, $vf4, $vf4\n\t"
            "vrsqrt Q, $vf0w, $vf4x\n\t"
            "vwaitq\n\t"
            "vmulq.xyz $vf5, $vf5, Q\n\t"
            "vnop\n\t"
            "sqc2 $vf5, 0(%2)\n\t"
            : "=m"(t) : "0"(t), "r"(pa));
        n.x = pa[0];
        n.y = pa[1];
        n.z = pa[2];
        t.y = 0.0f;
        t.z = -n.x;
        t.x = n.z;
    }

    dot = dot_vec3(&d, &n);
    reach = actor->bounding_radius * 1.25f;
    if (0.99f < dot) {
        side = reach;
        if (rand_short() & 1)
            side = -reach;
        vec3_scale(&scratch1, side, &t);
        add_vec3_each(&scratch0, &p, &scratch1);
        copy_vec3(&x, &scratch0);
        if (npc_step_aside_clear(actor, &x)) {
            found = 1;
        } else {
            vec3_scale(&scratch1, side, &t);
            sub_vec3_each(&scratch0, &p, &scratch1);
            copy_vec3(&x, &scratch0);
            if (npc_step_aside_clear(actor, &x)) {
                found = 1;
            } else {
                vec3_scale(&scratch1, actor->bounding_radius, &n);
                add_vec3_each(&scratch0, &p, &scratch1);
                copy_vec3(&x, &scratch0);
                /* nudge: branching on the return value lets GCC cross-jump the two final calls without sltu. */
                {
                    int clear = npc_step_aside_clear(actor, &x);

                    if (clear)
                        found = clear;
                    else
                        found = 0;
                }
            }
        }
    } else {
        if (other->attach)
            neg_vec3(&scratch0, path_point_position(other->attach));
        else
            neg_vec3(&scratch0, &other->right);
        if (dot_vec3(&scratch0, &n) < 0.0f) {
            vec3_scale(&scratch2, reach, &t);
            add_vec3_each(&scratch1, &p, &scratch2);
            copy_vec3(&x, &scratch1);
        } else {
            vec3_scale(&scratch2, reach, &t);
            sub_vec3_each(&scratch1, &p, &scratch2);
            copy_vec3(&x, &scratch1);
        }
        if (npc_step_aside_clear(actor, &x)) {
            found = 1;
        } else {
            vec3_scale(&scratch2, reach, &n);
            add_vec3_each(&scratch1, &p, &scratch2);
            copy_vec3(&x, &scratch1);
            {
                int clear = npc_step_aside_clear(actor, &x);

                if (clear)
                    found = clear;
                else
                    found = 0;
            }
        }
    }
    if (found) {
        copy_vec3(&((Npc *)actor)->move_target, &x);
        ((Npc *)actor)->step_radius = actor->bounding_radius * 0.25f;
    }
    return found;
}
