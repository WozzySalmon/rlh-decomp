/* camera_follow_distance 0x111570: the follow camera's eye distance from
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

#define KIND_DOOR 9   /* actor kind of a door (verified: findings.md) */

float camera_follow_distance(CameraActor *camera, RwV3d *look, RwV3d *eye, RwV3d *trail)
{
    RwV3d e, end, step, dir;
    void *hit;
    unsigned int count;
    int near_hit = 0, eases_in;
    float d, g, eased, result, ease;

    camera_follow_target();
    e.x = eye->x;
    e.y = eye->y;
    e.z = eye->z;
    count = camera_follow_probe(look, &e, &e, 0);
    eases_in = count < 15;
    step.x = trail->x * 0.2f;
    step.y = trail->y * 0.2f;
    step.z = trail->z * 0.2f;
    end.x = e.x + step.x;
    end.y = e.y + step.y;
    end.z = e.z + step.z;
    hit = actor_segment_query(0, look, &end, &e, 108, camera->words.distance + 0.5f);
    if (hit) {
        near_hit = 1;
        if (*(int *)((char *)hit + 0x20) == KIND_DOOR)
            eases_in = 0;
    }
    d = vu0_distance(look, &e);
    if (near_hit && 1.0f < d)
        d = d - 0.4f;
    g = camera_follow_eased;
    if (g < d) {
        ease = g + (d - g) / d * 0.2f;
        eased = 0.001f < ease ? ease : 0.001f;
        result = eased < d ? eased : d;
    } else if (d < g && eases_in) {
        ease = g + (d - g) / d * 0.2f;
        eased = 0.001f < ease ? ease : 0.001f;
        result = d < eased ? eased : d;
    } else {
        result = d;
    }
    if (!(0.25f < result))
        result = 0.25f;
    dir.x = eye->x - look->x;
    dir.y = eye->y - look->y;
    dir.z = eye->z - look->z;
    camera_vu0_normalize(&dir);
    eye->x = dir.x * result + look->x;
    eye->y = dir.y * result + look->y;
    eye->z = dir.z * result + look->z;
    camera_follow_eased = result;
    return result;
}
