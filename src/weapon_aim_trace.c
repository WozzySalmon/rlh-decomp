/* weapon_aim_trace 0x1481d0: UNCHECKED (match_check.py: NO MATCH, 39 words differ, ours 142 words, original 142;
 * the else arm's load and store schedule, the call's argument-move positions and the VU0 blocks' stack offsets).
 * The aim-trace helper for message 0x64's aim record.
 * Traces the aim ray of an aim record (message 0x64's data; verified from the disassembly, roles inferred): first asks aim_trace_find_actor (the game camera's view, the actor under the aim); when it finds one the ray from the record's start to that point is traced against the world surfaces and a nearer surface point replaces the hit point; when it finds none the ray runs 500 units along the record's direction through weapon_trace. The hit point, normal and actor go to the record, and the distance from the start to the hit point on VU0. */
#include "weapon.h"
#include "camera.h"
#include "collision.h"

/* The VU0 distance with both points copied into two u_long128 blocks (maths.h) through one float pointer each;
 * the VU0 asm writes $2 without naming it as clobbered, as the original's evidently did, so the pointers take
 * v1 and a2, as the original's lqc2 base registers do. */
static __inline__ float aim_vu0_distance(RwV3d *a, RwV3d *b)
{
    u_long128 va, vb;
    float *p, *q;
    float r;

    p = (float *)&va; q = (float *)&vb;
    p[0] = a->x; p[1] = a->y; p[2] = a->z;
    p[4] = b->x; p[5] = b->y; p[6] = b->z;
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
        : "=f"(r) : "r"(p), "r"(q) : "memory");
    return r;
}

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
    rec->distance = aim_vu0_distance(&from, &to);
}
