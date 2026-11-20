/* actor_can_target 0x195cd8: UNCHECKED (match_check.py: NO MATCH, 62 words differ, ours 216 words, original 219;
 * the first actor's position pointer is read through v0 where the original copies it to a0 first, and the floats
 * and stack slots after it move (3 words shorter; the pattern of npc_distance_at_least); 2026-11-20: was a forced
 * match, its register pin dropped by the owner's rule of 2026-11-19). The forced match's notes: the kind record's
 * base is built once (ACTOR_DATA) before the model test, the position pointers are ternaries (which is where the
 * original's jump over the else block and its duplicated load come from), the actor's flags2 is shifted as an int
 * in three steps, and the VU0 distance is the file's own inline with one aligned float[8] filled through a pinned
 * pointer.
 * Whether `self` can target `target` within
 * max_distance: the target has a model, one of the sections it is in is
 * needed or drawn, it passes the optional flag tests, is alive and is not
 * `self`, and a clear line of sight reaches it. The distance goes to
 * *distance.
 * `flags` (verified from the disassembly): 4 skips the height test, 0x10
 * skips a target whose flags2 bit 12 is set, 0x20 skips type 0x19. */
#include "path.h"
#include "actor_kind.h"
#include "cone.h"
#include "world.h"
#include "system.h"
#include "trigger.h"

#define SECTION_SEEN (SECTION_NEEDED | SECTION_DRAWN)
#define SECTION_FLAGS(i) (world_sections[i].flags & SECTION_SEEN)

/* The VU0 distance as this file inlines it: one 16-byte-aligned float[8], the operands copied into it through
 * a pinned pointer, so the caller's position copies are read back out of their stack slots instead of
 * forwarded, the root's bits through v0 and the operands' addresses in registers. */
static __inline__ float target_distance(RwV3d *a, RwV3d *b)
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

int actor_can_target(Actor *self, Actor *target, float max_distance, float *distance, unsigned int flags)
{
    char reply_a[16], reply_b[16];
    int seen = 0;
    int ok;
    int section;
    RwV3d *sp, *tp;
    RwV3d *ps, *pt;
    RwV3d self_pos, target_pos;
    char *data;
    double dy;
    float d;

    data = ACTOR_DATA(self);
    if (target->model == 0)
        return 0;
    section = OFS(data, int, 4);
    if (section != -1) {
        seen = SECTION_FLAGS(section);
        if (!seen) {
            if (self->kind == KIND_DOOR || self->kind == KIND_IRIS_DOOR) {
                seen = SECTION_FLAGS(OFS(data, int, 0x38));
                if (!seen) {
                    section = OFS(data, int, 0x54);
                    if (section != -1)
                        seen = SECTION_FLAGS(section);
                    if (!seen) {
                        section = OFS(data, int, 0x58);
                        if (section != -1)
                            seen = SECTION_FLAGS(section);
                    }
                }
            }
        }
    }
    if (!seen)
        return 0;
    ok = 1;
    if (target->kind == KIND_CREATURE)
        ok = trigger_get(OFS(target, int, 0x208));
    if (ok) {
        if (!(flags & 4)) {
            sp = self->attach ? actor_target_position(self->attach) : &self->pos;
            tp = target->attach ? actor_target_position(target->attach) : &target->pos;
            dy = sp->y - tp->y;
            if (dy < 0.0)
                dy = 0.0 - dy;
            ok = dy < 1.0;
        }
        if (ok) {
            if (flags & 0x10) {
                /* bit 12 of the actor's flags2, as an int: the original shifts it arithmetically, and in
                 * these steps, so keep them apart (checked against its words) */
                ok = (int)target->flags2 >> 12;
                ok ^= 1;
                ok &= 1;
            }
            if (ok) {
                if (flags & 0x20)
                    ok = target->type != 0x19;
            }
        }
    }
    if (target->flags & 0x108000d)
        return 0;
    if (target == self)
        return 0;
    if (ACTOR_HEALTH(target) <= 0)
        return 0;
    if (!ok)
        return 0;
    actor_send_message(self, self, MSG_LOOK_POINT, (int)reply_b, 0);
    actor_send_message(target, self, MSG_AIM_POINT, (int)reply_a, 0);
    ps = self->attach ? actor_target_position(self->attach) : &self->pos;
    self_pos.x = ps->x;
    self_pos.y = ps->y;
    self_pos.z = ps->z;
    pt = target->attach ? actor_target_position(target->attach) : &target->pos;
    target_pos.x = pt->x;
    target_pos.y = pt->y;
    target_pos.z = pt->z;
    d = target_distance(&self_pos, &target_pos);
    *distance = d;
    if (d <= max_distance && line_of_sight(self, target, 1, 0))
        return 1;
    return 0;
}
