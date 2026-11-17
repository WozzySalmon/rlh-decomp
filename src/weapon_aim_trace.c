/* weapon_aim_trace 0x1481d0: byte for byte the original's (match_check.py: MATCH, 2026-11-17, the two VU0 operand pointers pinned to v1/a2, the call's arguments pinned to a0-a3/t0-t3 and fed through empty asms, and an inlined member-wise record store).
 * The aim-trace helper for message 0x64's aim record.
 * Traces the aim ray of an aim record (message 0x64's data; verified from the disassembly, roles inferred): first asks aim_trace_find_actor (the game camera's view, the actor under the aim); when it finds one the ray from the record's start to that point is traced against the world surfaces and a nearer surface point replaces the hit point; when it finds none the ray runs 500 units along the record's direction through weapon_trace. The hit point, normal and actor go to the record, and the distance from the start to the hit point on VU0. */
#include "weapon.h"
#include "camera.h"
#include "collision.h"

/* The VU0 distance with both points copied into one 16-byte aligned float[8], the first vector reached through v1
 * and the second through a2, as the original's two lqc2s do (verified in the words). */
static __inline__ float aim_vu0_distance(RwV3d *a, RwV3d *b)
{
    float v[8] __attribute__((aligned(16)));
    register float *pa asm("$3");   /* nudge: the original's first lqc2 base is v1 */
    register float *pb asm("$6");   /* nudge: the original's second lqc2 base is a2 */
    float r;

    pa = v; pb = v + 4;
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
        : "=f"(r) : "r"(pa), "r"(pb) : "$2", "memory");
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
    register float k asm("$f3");   /* nudge: the original materialises 500.0 into f3 */
    register int aa0 asm("$4"); register RwV3d *aa1 asm("$5");
    register RwV3d *aa2 asm("$6"); register int *aa3 asm("$7");
    register RwV3d *aa4 asm("$8"); register RwV3d *aa5 asm("$9");
    register int aa6 asm("$10") = 0; register int aa7 asm("$11") = 0;
    /* nudge: weapon_trace's eight arguments stay in a0-a3/t0-t3 until the call */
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
        asm volatile("" : : "r"(aa0), "r"(aa1), "r"(aa2), "r"(aa3), "r"(aa4), "f"(k));
        /* compiler barrier: without it sched1 hoists dir's address above the branch, making it a plain beq
         * instead of the original's beql with the start point's x load in the annulled delay slot */
        asm volatile("");
        aa5 = &normal;
        asm volatile("" : : "r"(aa5), "r"(aa6), "r"(aa7));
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
