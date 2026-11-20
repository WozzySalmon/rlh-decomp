/* ambience_message 0x128780: UNCHECKED (match_check.py: NO MATCH, 94 words differ, ours 188 words, original 191;
 * the first actor's position pointer is read through other registers where the original copies it to a0 first, and
 * the floats and stack slots after it move (the pattern of npc_distance_at_least); 2026-11-20: was a forced match,
 * its register pin and two empty asms dropped by the owner's rule of 2026-11-19). The forced match's notes: an
 * empty-asm liveness nudge makes reorg annul the two guard branch delay slots.
 * Messages 1 and 2 switch an ambience volume on
 * and off; a room-wide one (radius 0, no target) sets or restores the room
 * ambient. Message 0xc asks what this volume gives the sender: when the
 * sender is within the radius and the radius is smaller than the best so
 * far, fills in the colour, an intensity faded towards the edge, and the
 * radius. Returns 1 for those, else 0. */
#include "light.h"
#include "maths.h"

static __inline__ float ambience_distance(RwV3d *a, RwV3d *b)
{
    float v[8] __attribute__((aligned(16)));
    float *pa;
    float r;

    pa = v;
    pa[0] = a->x; pa[1] = a->y; pa[2] = a->z;
    pa[4] = b->x; pa[5] = b->y; pa[6] = b->z;
    __asm__ __volatile__(
        "lqc2 $vf4, 0(%1)\n\t"
        "lqc2 $vf5, 0(%2)\n\t"
        "vsub.xyz $vf5, $vf5, $vf4\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vsqrt Q, $vf4x\n\t"
        "vwaitq\n\t"
        "cfc2 $2, $vi22\n\t"
        "mtc1 $2, %0"
        : "=f"(r) : "r"(pa), "r"(v + 4) : "$2", "memory");
    return r;
}

int ambience_message(Actor *actor, Actor *sender, int message, AmbienceQuery *query)
{
    union {
        RoomAmbient ambient;
        float pts[8];
    } buf;
    RoomAmbient lit;
    AmbienceData *d = (AmbienceData *)(ACTOR_DATA(actor));
    int v0_live;
    float radius;

    if ((unsigned int)(message - 1) < 2) {
        d->on = message == 1;
        if (d->radius == 0.0f && d->target == -1) {
            if (d->on) {
                memset(&lit, 0, sizeof lit);
                lit.colour = d->colour;
                lit.intensity = d->intensity;
                lit.radius = 20.0f;
                lit.intensity2 = d->intensity;
                lit.flags = d->flags;
                lit.owner = actor;
                buf.ambient = lit;
                set_room_ambient(&buf.ambient);
            } else {
                set_room_ambient(&default_room_ambient);
            }
        }
        return 1;
    }
    if (message != 0xc)
        return 0;
    if (!d->on)
        return 1;
    radius = d->radius;
    if (!(0.0f < radius))
        goto ret1;
    if (d->target != -1) {
        if (actor_by_decl_index(d->target) != sender) {
ret1:
            return 1;
        }
        radius = d->radius;
    }
    {
        RwV3d *p, *q;
        float dist, intensity;

        p = sender->attach ? actor_target_position(sender->attach) : &sender->pos;
        buf.pts[0] = p->x;
        buf.pts[1] = p->y;
        buf.pts[2] = p->z;
        q = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
        buf.pts[4] = q->x;
        buf.pts[5] = q->y;
        buf.pts[6] = q->z;
        dist = ambience_distance((RwV3d *)&buf.pts[0], (RwV3d *)&buf.pts[4]);
        if (!(dist < radius))
            goto ret1;
        if (!(d->radius < query->radius))
            goto ret1;
        dist = dist + dist - radius;
        if (dist < 0.0f)
            dist = 0.0f;
        intensity = d->intensity;
        if (d->inner != 0.0f) {
            if (d->inner < dist / radius)
                intensity = query->outside_intensity
                    + (intensity - query->outside_intensity) * ((radius - dist) / (radius - radius * d->inner));
        } else {
            intensity = intensity + dist / radius * (query->outside_intensity - intensity);
        }
        query->intensity = intensity;
        query->colour = d->colour;
        query->radius = d->radius;
    }
    goto ret1;
}
