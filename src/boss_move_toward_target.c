/* boss_move_toward_target 0x107860: UNCHECKED (match_check.py: NO MATCH, 152 words differ, ours 352 words, original 352; the direction and side copies match through +0x298; the perpendicular block's operand loads and the step/scale copy groups still differ). Moves a boss toward a target (the argument, else the boss's own target at +0x27c). With a line of sight (and `use_path` set) it steps straight at the target's position: running (`run` set: path_step_run, with the speed lowered by 2 when it is over 10 while the clip is 42) or walking (path_step_walk, the same with clip 41), or, with `use_path` clear, actor_keep_away / actor_walk_until_distance; the result is the step's. Without them it goes round the nearest candidate target (boss_nearest_target): it takes the ground-plane direction from that actor to the boss, the two points 2 to either side of the boss across it, picks one by which is nearer the target (swapped by use_path), and steps toward the point (nearest + half the sum of its two floats at +0x17c and +0x180) along that side's direction, at speed 1.0; it returns 0 when `use_path` is set, else 1 when the boss is the speed's distance or further from the target (verified: the arithmetic and calls; the meanings of the parameters and floats inferred). Without a line of sight it returns 1 at once when `avoid` is clear and `use_path` set (verified branch). */
#include "creature_update.h"
#include "cone.h"
#include "path.h"

OWN(0x40f56c, Actor *boss_nearest_target);

/* The VU0 distance of two vectors as this file has it: the points copied into the caller's dead slots, then
 * into one 16-byte-aligned float[8] with the second four floats on. */
static __inline__ float boss_vu0_distance_slots(RwV3d *a, RwV3d *b, RwV3d *s0, RwV3d *s1)
{
    float v[8] __attribute__((aligned(16)));
    volatile float *p0 = (volatile float *)s0;   /* nudge: the original's copies are read back, not folded */
    volatile float *p1 = (volatile float *)s1;
    float r;

    p0[0] = a->x; p0[1] = a->y; p0[2] = a->z;
    p1[0] = b->x; p1[1] = b->y; p1[2] = b->z;
    v[0] = s0->x; v[1] = s0->y; v[2] = s0->z;
    v[4] = s1->x; v[5] = s1->y; v[6] = s1->z;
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
        : "=f"(r) : "r"(v), "r"(v + 4) : "$2", "memory");
    return r;
}

int boss_move_toward_target(Creature *creature, int use_path, int avoid, int run, float speed, Actor *target)
{
    RwV3d point __attribute__((aligned(16)));
    RwV3d boss_pos;
    RwV3d target_pos;
    RwV3d unit;
    RwV3d candidate_far;
    RwV3d side __attribute__((aligned(16)));   /* first the line from the nearest actor, then the perpendicular */
    RwV3d plus;
    RwV3d minus;
    RwV3d step __attribute__((aligned(16)));
    RwV3d scaled;
    RwV3d *p1, *p2, *p3, *p4;
    float d_left, d_right, rad;

    if (!target)
        target = creature->target;
    if (line_of_sight((Actor *)creature, target, 0, 0) && use_path) {
        p1 = target->attach ? actor_target_position(target->attach) : &target->pos;
        point.x = p1->x; point.y = p1->y; point.z = p1->z;
        if (run) {
            if (creature->anim->clip == 42 && 10.0f < speed)
                speed -= 2.0f;
            if (use_path)
                return path_step_run((Actor *)creature, (PathNode *)&point, speed);
            return actor_keep_away((Actor *)creature, &point, speed);
        }
        if (creature->anim->clip == 41 && 10.0f < speed)
            speed -= 2.0f;
        if (use_path)
            return path_step_walk((Actor *)creature, &point, speed);
        return actor_walk_until_distance((Actor *)creature, &point, speed);
    }
    if (!avoid && use_path)
        return 1;
    p2 = boss_nearest_target->attach ? actor_target_position(boss_nearest_target->attach) : &boss_nearest_target->pos;
    point.x = p2->x; point.y = p2->y; point.z = p2->z;
    p3 = creature->attach ? actor_target_position(creature->attach) : &creature->pos;
    boss_pos.x = p3->x; boss_pos.y = p3->y; boss_pos.z = p3->z;
    p4 = target->attach ? actor_target_position(target->attach) : &target->pos;
    target_pos.x = p4->x; target_pos.y = p4->y; target_pos.z = p4->z;
    target_pos.y = point.y;
    boss_pos.y = point.y;   /* all three on the nearest actor's height: only the ground plane counts */
    {   /* nudge: operand registers */
        register float px asm("$f2") = point.x;
        register float py asm("$f4") = point.y;
        register float bx asm("$f1") = boss_pos.x;
        register float bz asm("$f0") = boss_pos.z;
        register float pz asm("$f3") = point.z;
        RwV3d *sd = &side;
        unit.x = bx - px;
        unit.y = boss_pos.y - py;
        *(volatile float *)&unit.z = bz - pz;   /* nudge: store early */
        side.x = unit.x;
        sd->y = unit.y;
        sd->z = *(volatile float *)&unit.z;
    }
    boss_vu0_normalize_in_place(&side);
    {   /* nudge: the original's plus/minus operands keep these float registers */
        register float sx asm("$f5") = side.x;
        register float sy asm("$f0") = side.y;
        register float bxx asm("$f7") = boss_pos.x;
        register float bzz asm("$f3") = boss_pos.z;
        register float txx asm("$f2") = target_pos.x;
        register float tzz asm("$f1") = target_pos.z;
        register float byy asm("$f8") = boss_pos.y;
        unit.x = sx; unit.y = sy; unit.z = side.z;
        side.z = sx * -2.0f;
        side.x = unit.z + unit.z;
        side.y = 0.0f;
        plus.x = bxx + side.x; plus.y = byy + side.y; plus.z = bzz + side.z;
        minus.x = bxx - side.x; minus.y = byy - side.y; minus.z = bzz - side.z;
        d_right = (plus.x - txx) * (plus.x - txx) + (plus.z - tzz) * (plus.z - tzz);
        d_left = (minus.x - txx) * (minus.x - txx) + (minus.z - tzz) * (minus.z - tzz);
    }
    rad = (ACTOR_FIELD(boss_nearest_target, float, 0x17c) + ACTOR_FIELD(boss_nearest_target, float, 0x180)) * 0.5f;
    if (d_right < d_left) {
        if (use_path) {
            step.x = plus.x - point.x; step.y = plus.y - point.y; step.z = plus.z - point.z;
        } else {
            step.x = minus.x - point.x; step.y = minus.y - point.y; step.z = minus.z - point.z;
        }
    } else {
        if (use_path) {
            step.x = minus.x - point.x; step.y = minus.y - point.y; step.z = minus.z - point.z;
        } else {
            step.x = plus.x - point.x; step.y = plus.y - point.y; step.z = plus.z - point.z;
        }
    }
    {   /* nudge: the original writes its step copies through address registers and reads them back */
        volatile float *q = (volatile float *)&unit;
        volatile float *r = (volatile float *)&step;
        q[0] = step.x; q[1] = step.y; q[2] = step.z;
        r[0] = q[0]; r[1] = q[1]; r[2] = q[2];
    }
    boss_vu0_normalize_in_place(&step);
    unit.x = step.x; unit.y = step.y; unit.z = step.z;
    scaled.x = rad * step.x; scaled.y = rad * step.y; scaled.z = rad * step.z;
    candidate_far.x = point.x + scaled.x;
    candidate_far.y = point.y + scaled.y;
    candidate_far.z = point.z + scaled.z;
    if (run)
        path_step_run((Actor *)creature, (PathNode *)&candidate_far, 1.0f);
    else
        path_step_walk((Actor *)creature, &candidate_far, 1.0f);
    if (use_path)
        return 0;
    return speed <= boss_vu0_distance_slots(&boss_pos, &target_pos, &step, &scaled);
}
