/* camera_follow_distance 0x111570: byte for byte the original's (match_check.py: MATCH, 2026-11-21, since its VU0
 * distance and normalize are written out where they are used).
 * The distance copies its two points into dir and ev, then into an aligned float[8] (maths.h's VU0_DISTANCE_T8);
 * the normalize fills ev's slot through a float pointer (VU0_NORMALIZE_AT). The ease factor is local to each
 * branch and the distance stays out of eased until the inner test.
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

float camera_follow_distance(CameraActor *camera, RwV3d *look, RwV3d *eye, RwV3d *trail)
{
    float lx = look->x;
    float ly = look->y;
    float lz = look->z;
    CameraWords *words = (CameraWords *)ACTOR_DATA(&camera->actor);
    RwV3d e, trail_copy, end, step, dir, ev;
    float t[8] __attribute__((aligned(16)));
    Actor *hit;
    unsigned int count;
    int near_hit = 0, eases_in;
    float d;
    float g;
    float result;
    float eased;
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
    hit = actor_segment_query(0, look, &end, &e, 108, words->distance + 0.5f);
    if (hit) {
        near_hit = 1;
        if (hit->kind == KIND_DOOR)
            eases_in = 0;
    }
    lx = look->x; ly = look->y; lz = look->z;
    end.x = lx; end.y = ly; end.z = lz;
    step.x = e.x; step.y = e.y; step.z = e.z;
    dir.x = end.x; dir.y = end.y; dir.z = end.z;
    ev.x = step.x; ev.y = step.y; ev.z = step.z;
    VU0_DISTANCE_T8(d, t, dir, ev);
    if (near_hit && 1.0f < d)
        d = d - 0.4f;
    g = camera_follow_eased;
    if (g < d) {
        float factor = 0.2f;
        floor = 0.001f;
        ease = g + (d - g) / d * factor;
        eased = (floor < ease) ? ease : (floor + 0.0f);
        result = eased < d ? eased : d;
        eased = result;
    } else {
        if (d < g && eases_in) {
            float factor = 0.2f;
            floor = 0.001f;
            ease = g + (d - g) / d * factor;
            eased = (floor < ease) ? ease : (floor + 0.0f);
            result = d < eased ? eased : d;
            eased = result;
        } else {
            eased = d;
        }
    }
    result = 0.25f < eased ? eased : 0.25f;
    eased = result;
    dir.x = eye->x - lx;
    dir.y = eye->y - ly;
    dir.z = eye->z - lz;
    {
        float *pa = (float *)&ev;

        pa[0] = dir.x; pa[1] = dir.y; pa[2] = dir.z;
        VU0_NORMALIZE_AT(pa);
        dir.x = pa[0]; dir.y = pa[1]; dir.z = pa[2];
    }
    eye->x = dir.x * eased + lx;
    eye->y = dir.y * eased + ly;
    eye->z = dir.z * eased + lz;
    dir.x = eye->x; dir.y = eye->y; dir.z = eye->z;
    camera_follow_eased = eased;
    return eased;
}
