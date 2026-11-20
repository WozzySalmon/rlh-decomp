/* camera_follow_distance 0x111570: UNCHECKED (match_check.py: NO MATCH, 151 words differ, ours 225 words, original
 * 229; the block is reached through other registers where the original uses v0, and the floats and stack slots
 * after it move (the pattern of npc_distance_at_least); the eased value takes another float register; 2026-11-20:
 * was a forced match, its four register pins dropped by the owner's rule of 2026-11-19). The forced match's notes:
 * separating the pre-clamp result from eased, restoring the eye position into dir after the final stores, and
 * keeping the clamp copy while the normalize scratch pointer is computed after the eye.x load.
 * The follow camera's eye distance from
 * its look point, eased. The probe pulls the desired eye in; then an actor
 * query (radius word 12 + 0.5, options 0x6c) from the look point to that
 * eye plus 0.2 of the trailing direction: an actor hit pulls the distance
 * in by 0.4 when over 1.0, and a door (kind 9) or all four corners hit
 * (15 probes) lets a nearer distance snap in rather than ease. The eased
 * distance (camera_follow_eased) grows or shrinks by a fifth of the gap
 * relative to the new distance (at least 0.001, not past it) and is at
 * least 0.25. The eye is placed that far from the look point along the
 * look-to-desired-eye direction. Returns the distance. */
#include "camera_actor.h"
#include "actor_kind.h"

OWN(0x40f60c, float camera_follow_eased);   /* gp-relative here (own_fix.py) */

static __inline__ float distance_local(RwV3d *a, RwV3d *b, RwV3d *s0, RwV3d *s1, float *t)
{
    float *pa;
    float r;

    s0->x = a->x; s0->y = a->y; s0->z = a->z;
    s1->y = b->y; s1->z = b->z; s1->x = b->x;
    pa = t;
    pa[0] = s0->x; pa[1] = s0->y; pa[2] = s0->z;
    pa[4] = s1->x; pa[5] = s1->y; pa[6] = s1->z;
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
        : "=f"(r) : "r"(pa), "r"(t + 4) : "$2", "memory");
    return r;
}

static __inline__ void normalize_local(RwV3d *v, float *w)
{
    w[0] = v->x; w[1] = v->y; w[2] = v->z;
    __asm__ __volatile__(
        "lqc2 $vf5, 0(%0)\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vrsqrt Q, $vf0w, $vf4x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz $vf5, $vf5, Q\n\t"
        "vnop\n\t"
        "sqc2 $vf5, 0(%0)\n\t"
        : : "r"(w) : "memory");
    v->x = w[0]; v->y = w[1]; v->z = w[2];
}

float camera_follow_distance(CameraActor *camera, RwV3d *look, RwV3d *eye, RwV3d *trail)
{
    float lx = look->x;
    float ly = look->y;
    float lz = look->z;
    CameraWords *words = (CameraWords *)ACTOR_DATA(&camera->actor);
    RwV3d e, trail_copy, end, step, dir, ev;
    float v[8] __attribute__((aligned(16)));
    float *evp;
    Actor *hit;
    unsigned int count;
    int near_hit = 0, eases_in;
    float d;
    float g;
    float result;
    float eased;
    float factor;
    float floor;
    float ease;

    camera_follow_target();
    e.x = eye->x;
    e.y = eye->y;
    e.z = eye->z;
    trail_copy.x = trail->x;
    trail_copy.y = trail->y;
    trail_copy.z = trail->z;
    count = camera_follow_probe(look, &e, &e, 0);
    eases_in = count < 15;
    step.x = trail->x * 0.2f;
    step.y = trail->y * 0.2f;
    step.z = trail->z * 0.2f;
    end.x = e.x + step.x;
    end.y = e.y + step.y;
    end.z = e.z + step.z;
    hit = actor_segment_query(words->distance + 0.5f, 0, look, &end, &e, 108);
    if (hit) {
        near_hit = 1;
        if (hit->kind == KIND_DOOR)
            eases_in = 0;
    }
    lx = look->x; ly = look->y; lz = look->z;
    end.x = lx; end.y = ly; end.z = lz;
    step.y = e.y; step.z = e.z; step.x = e.x;
    d = distance_local(&end, &step, &dir, &ev, v);
    if (near_hit && 1.0f < d)
        d = d - 0.4f;
    g = camera_follow_eased;
    if (g < d) {
        factor = 0.2f;
        floor = 0.001f;
        ease = g + (d - g) / d * factor;
        eased = (floor < ease) ? ease : (floor + 0.0f);
        result = eased < d ? eased : d;
        eased = result;
    } else {
        eased = d;
        if (d < g && eases_in) {
            factor = 0.2f;
            floor = 0.001f;
            ease = g + (d - g) / d * factor;
            eased = (floor < ease) ? ease : (floor + 0.0f);
            result = d < eased ? eased : d;
            eased = result;
        }
    }
    result = 0.25f < eased ? eased : 0.25f;
    eased = result;
    dir.x = eye->x - lx;
    evp = (float *)&ev;
    dir.y = eye->y - ly;
    dir.z = eye->z - lz;
    normalize_local(&dir, evp);
    eye->x = dir.x * eased + lx;
    eye->y = dir.y * eased + ly;
    eye->z = dir.z * eased + lz;
    dir.x = eye->x; dir.y = eye->y; dir.z = eye->z;
    camera_follow_eased = eased;
    return eased;
}
