/* weapon_aim_trace 0x1481d0: UNCHECKED (match_check.py: NO MATCH, 32 words differ, ours 142 words, original 142;
 * the else arm's load and store schedule and the call's argument-move positions; 2026-11-21: the VU0 distance is
 * written out with maths.h's VU0_DISTANCE_T8, which put its blocks at the original's stack offsets, 39 -> 32).
 * The aim-trace helper for message 0x64's aim record.
 * Traces the aim ray of an aim record (message 0x64's data; verified from the disassembly, roles inferred): first asks aim_trace_find_actor (the game camera's view, the actor under the aim); when it finds one the ray from the record's start to that point is traced against the world surfaces and a nearer surface point replaces the hit point; when it finds none the ray runs 500 units along the record's direction through weapon_trace. The hit point, normal and actor go to the record, and the distance from the start to the hit point on VU0. */
#include "weapon.h"
#include "camera.h"
#include "collision.h"


/* An inlined member-wise store. Written out in the caller, the record's point and normal go through other
 * argument registers and the compiler reloads values across the inline VU0 block (verified in the words). */
static __inline__ void aim_v3_store(RwV3d *d, RwV3d *s)
{
    d->x = s->x; d->y = s->y; d->z = s->z;
}

void weapon_aim_trace(void *data)
{
    AimRecord *rec = (AimRecord *)data;
    RwV3d point, surface, normal, from, to, scaled;
    float t[8] __attribute__((aligned(16)));
    float k;
    int aa0;
    RwV3d *aa1, *aa2;
    int *aa3;
    RwV3d *aa4;
    RwV3d *aa5;
    int aa6 = 0;
    int aa7 = 0;
    RwV3d *dir;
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
        dir = &rec->direction;
        from.x = rec->from.x; from.y = rec->from.y; from.z = rec->from.z;
        aa0 = 0; aa1 = &from; aa2 = &to; aa3 = &actor_hit;
        aa4 = &point;
        k = 500.0f;
        /* The empty asm with the argument operands makes each move sit next to the corresponding float load or
         * store in the original's else arm; an empty asm on its own leaves them all after the direction's muls. */
        aa5 = &normal;
        scaled.y = dir->y * k;
        scaled.z = dir->z * k;
        scaled.x = dir->x * k;
        /* The two zero arguments are set here so their moves land between the direction's loads, as in the
         * original; with them beside aa5 the compiler emits both before the first load. */
        aa6 = 0; aa7 = 0;
        to.y = from.y + scaled.y;
        to.z = from.z + scaled.z;
        to.x = from.x + scaled.x;
        actor_hit = 0;
        weapon_trace(aa0, aa1, aa2, aa3, aa4, aa5, aa6, aa7);
        hit = (Actor *)actor_hit;
    }
    aim_v3_store(&rec->point, &point);
    rec->target = hit;
    aim_v3_store(&rec->normal, &normal);
    from.x = rec->from.x; from.y = rec->from.y; from.z = rec->from.z;
    to.x = point.x; to.y = point.y; to.z = point.z;
    VU0_DISTANCE_T8(rec->distance, t, from, to);
}
