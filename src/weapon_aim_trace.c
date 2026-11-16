/* weapon_aim_trace 0x1481d0: UNCHECKED (match_check.py: NO MATCH, 76 words differ, ours 138 words, original 142; the outer if's branch is now the original's beql with the start point's x load in its annulled delay slot, and the else arm opens with the direction's address as the original does (an empty asm after the start point copy is what keeps the scheduler from hoisting the direction above the branch); left: the else arm's start point stores and the scaled direction's mul/store order are scheduled differently, the record's point/normal blocks use other pointer registers, and the VU0 helper forwards what the original reloads).
 * Traces the aim ray of an aim record (message 0x64's data; verified from the disassembly, roles inferred): first asks aim_trace_find_actor (the game camera's view, the actor under the aim); when it finds one the ray from the record's start to that point is traced against the world surfaces and a nearer surface point replaces the hit point; when it finds none the ray runs 500 units along the record's direction through weapon_trace. The hit point, normal and actor go to the record, and the distance from the start to the hit point on VU0. */
#include "weapon.h"
#include "camera.h"
#include "collision.h"

/* The distance from *a to *b on VU0 with both copied into 16-byte aligned temporaries, the result through v0 (verified in the words). */
static __inline__ float aim_vu0_distance(RwV3d *a, RwV3d *b)
{
    float va[4] __attribute__((aligned(16)));
    float vb[4] __attribute__((aligned(16)));
    float r;

    va[0] = a->x; va[1] = a->y; va[2] = a->z;
    vb[0] = b->x; vb[1] = b->y; vb[2] = b->z;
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
        : "=f"(r) : "r"(va), "r"(vb) : "$2", "memory");
    return r;
}

void weapon_aim_trace(void *data)
{
    AimRecord *rec = (AimRecord *)data;
    RwV3d point, surface, normal, from, to, scaled;
    RwV3d *dir;
    RwV3d *vp;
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
        asm volatile("");   /* compiler barrier: without it sched1 hoists dir's address above the branch, beq
                             * instead of the original's beql, and the delay-slot load is lost */
        scaled.z = dir->z * 500.0f;
        scaled.y = dir->y * 500.0f;
        scaled.x = dir->x * 500.0f;
        to.z = from.z + scaled.z;
        to.y = from.y + scaled.y;
        to.x = from.x + scaled.x;
        actor_hit = 0;
        weapon_trace(0, &from, &to, &actor_hit, &point, &normal, 0, 0);
        hit = (Actor *)actor_hit;
    }
    vp = &rec->point;
    vp->x = point.x; vp->y = point.y; vp->z = point.z;
    rec->target = hit;
    vp = &rec->normal;
    vp->x = normal.x; vp->y = normal.y; vp->z = normal.z;
    from.x = rec->from.x; from.y = rec->from.y; from.z = rec->from.z;
    to.x = point.x; to.y = point.y; to.z = point.z;
    rec->distance = aim_vu0_distance(&from, &to);
}
