/* weapon_aim_trace 0x1481d0: byte for byte the original's (match_check.py: MATCH, 2026-11-22).
 * The aim-trace helper for message 0x64's aim record (verified from the disassembly, roles inferred): first asks
 * aim_trace_find_actor (the game camera's view, the actor under the aim); when it finds one the ray from the
 * record's start to that point is traced against the world surfaces and a nearer surface point replaces the hit
 * point; when it finds none the ray runs 500 units along the record's direction through weapon_trace. The hit
 * point, normal and actor go to the record, and the distance from the start to the hit point on VU0. */
#include "weapon.h"
#include "camera.h"
#include "collision.h"

static __inline__ void aim_v3_scale(RwV3d *d, RwV3d *s, float k)
{
    set_vec3(d, s->x * k, s->y * k, s->z * k);
}

void weapon_aim_trace(void *data)
{
    AimRecord *rec = (AimRecord *)data;
    RwV3d point, surface, normal, from, to, scaled;
    float t[8] __attribute__((aligned(16)));
    Actor *hit;
    int actor_hit;
    int section;

    normal.x = 0.0f;
    normal.y = 0.0f;
    normal.z = 0.0f;
    if (aim_trace_find_actor(&game_camera, 255, 223, &hit, &point, 1)) {
        section = camera_section(&game_camera);
        from.x = rec->from.x; from.y = rec->from.y; from.z = rec->from.z;
        to.x = point.x; to.y = point.y; to.z = point.z;
        if (collision_trace_ray_surface(&from, &to, &surface, &normal, 0, 0, 0, section)) {
            point.x = surface.x; point.y = surface.y; point.z = surface.z;
        }
    } else {
        from.x = rec->from.x; from.y = rec->from.y; from.z = rec->from.z;
        aim_v3_scale(&scaled, &rec->direction, 500.0f);
        to.x = from.x + scaled.x; to.y = from.y + scaled.y; to.z = from.z + scaled.z;
        actor_hit = 0;
        weapon_trace(0, &from, &to, &actor_hit, &point, &normal, 0, 0);
        hit = (Actor *)actor_hit;
    }
    copy_vec3(&rec->point, &point);
    rec->target = hit;
    copy_vec3(&rec->normal, &normal);
    from.x = rec->from.x; from.y = rec->from.y; from.z = rec->from.z;
    to.x = point.x; to.y = point.y; to.z = point.z;
    VU0_DISTANCE_T8(rec->distance, t, from, to);
}
