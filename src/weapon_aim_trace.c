/* weapon_aim_trace 0x1481d0: byte for byte the original's (match_check.py: MATCH, 2026-11-22).
 * The aim-trace helper for message 0x64's aim record (verified from the disassembly, roles inferred): first asks
 * aim_trace_find_actor (the game camera's view, the actor under the aim); when it finds one the ray from the
 * record's start to that point is traced against the world surfaces and a nearer surface point replaces the hit
 * point; when it finds none the ray runs 500 units along the record's direction through weapon_trace. The hit
 * point, normal and actor go to the record, and the distance from the start to the hit point on VU0. */
#include "weapon.h"
#include "camera.h"
#include "collision.h"


/* An inlined member-wise store. Written out in the caller, the record's point and normal go through other
 * argument registers and the compiler reloads values across the inline VU0 block (verified in the words). */
static __inline__ void aim_v3_store(RwV3d *d, RwV3d *s)
{
    d->x = s->x; d->y = s->y; d->z = s->z;
}

/* nudge: passing x, y, z as arguments makes GCC evaluate the direction multiplies right-to-left
 * (z, y, x) and hold all three live, matching the original's else arm. */
static __inline__ void aim_v3_set(RwV3d *d, float x, float y, float z)
{
    d->x = x; d->y = y; d->z = z;
}

static __inline__ void aim_v3_scale(RwV3d *d, RwV3d *s, float k)
{
    aim_v3_set(d, s->x * k, s->y * k, s->z * k);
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
    aim_v3_store(&rec->point, &point);
    rec->target = hit;
    aim_v3_store(&rec->normal, &normal);
    from.x = rec->from.x; from.y = rec->from.y; from.z = rec->from.z;
    to.x = point.x; to.y = point.y; to.z = point.z;
    VU0_DISTANCE_T8(rec->distance, t, from, to);
}
