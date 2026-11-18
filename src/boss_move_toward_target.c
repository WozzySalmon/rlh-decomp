/* boss_move_toward_target 0x107860: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since the
 * round trip's base, the per-component reuse of the step values in the products and the two fences that place that
 * base's addiu after the three unit stores give the original's words).
 * Moves a boss toward a target (the argument, else the boss's own target at +0x27c). With a line of sight (and
 * `use_path` set) it steps straight at the target's position: running (`run` set: path_step_run, with the speed
 * lowered by 2 when it is over 10 while the clip is 42) or walking (path_step_walk, the same with clip 41), or,
 * with `use_path` clear, actor_keep_away / actor_walk_until_distance; the result is the step's. Without them it
 * goes round the nearest candidate target (boss_nearest_target): it takes the ground-plane direction from that
 * actor to the boss, the two points 2 to either side of the boss across it, picks one by which is nearer the
 * target (swapped by use_path), and steps toward the point (nearest + half the sum of its two floats at +0x17c and
 * +0x180) along that side's direction, at speed 1.0; it returns 0 when `use_path` is set, else 1 when the boss is
 * the speed's distance or further from the target (verified: the arithmetic and calls; the meanings of the
 * parameters and floats inferred). Without a line of sight it returns 1 at once when `avoid` is clear and
 * `use_path` set (verified branch). */
#include "creature_update.h"
#include "cone.h"
#include "path.h"

OWN(0x40f56c, Actor *boss_nearest_target);

/* The VU0 distance of two vectors as this file has it: the points copied into the caller's dead slots, then
 * into one 16-byte-aligned float[8] with the second four floats on. */
static __inline__ float boss_vu0_distance_slots(RwV3d *a, RwV3d *b, RwV3d *s0, RwV3d *s1)
{
    float v[8] __attribute__((aligned(16)));
    RwV3d *p0 = s0;
    RwV3d *p1 = s1;
    float r;
    register float *pv asm("$2");   /* nudge: the original keeps &v[0] in $2 (v0) for every store after the first
                                     * and for the lqc2, so the later stores are 4(v0)/8(v0)/16(v0), not sp offsets */
    float *pv1;

    /* nudge: the six copies' registers (and the a->z load ordered before a->y); with them the whole helper's
     * copy block, its reloads and its lqc2 operands match the original */
    { register float ax asm("$f4") = a->x; register float az asm("$f0") = a->z;
      register float bx_ asm("$f1") = b->x; register float ay asm("$f5") = a->y;
      register float by asm("$f2") = b->y; register float bz_ asm("$f3") = b->z;
      p0->x = ax; p0->z = az; p1->x = bx_;
      p0->y = ay; p1->y = by; p1->z = bz_; }
    pv = v;
    pv1 = pv + 4;
    v[0] = p0->x;
    pv[1] = p0->y;
    pv[2] = p0->z;
    pv[4] = p1->x; pv[5] = p1->y; pv[6] = p1->z;
    __asm__ __volatile__(
        "lqc2 $vf4, 0(%2)\n\t"
        "lqc2 $vf5, 0(%1)\n\t"
        "vsub.xyz $vf5, $vf5, $vf4\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vsqrt Q, $vf4x\n\t"
        "vwaitq\n\t"
        "cfc2 $2, $vi22\n\t"
        "mtc1 $2, %0"
        : "=f"(r) : "r"(pv1), "r"(pv) : "$2", "memory");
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
    RwV3d *p1, *p2, *p3, *p4, *sd;
    float d_left, d_right;
    float rad;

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
        register float px asm("$f2") = point.x;   /* nudge: point.x's register; the rest of this block's operands
                                                   * need no pin */
        float py = point.y;
        float bx = boss_pos.x;
        float bz = boss_pos.z;
        float pz = point.z;
        sd = &side;
        unit.x = bx - px;
        unit.y = boss_pos.y - py;
        unit.z = bz - pz;
        side.x = unit.x;
        sd->y = unit.y;
        sd->z = *(volatile float *)&unit.z;
    }
    boss_vu0_normalize_in_place(&side);
    {   /* nudge: the two boss words' registers; the statement order below does the rest of the allocation */
        float sx = side.x;
        register float bx asm("$f7") = boss_pos.x;
        register float bz asm("$f3") = boss_pos.z;
        float tx = target_pos.x;
        float tz = target_pos.z;
        float sz;
        float sgx;
        float sx2;
        unit.x = sx;
        unit.y = sd->y;
        sx = -2.0f * sx;
        sz = sd->z;
        unit.z = sz;
        {   /* the original builds the kind's data block base once (lw then addiu v0,360) and reads the two
             * floats at +0x14 and +0x18 off it: the nearest target's own +0x17c and +0x180 words */
            char *nd = ACTOR_DATA(boss_nearest_target);
            rad = (ACTOR_FIELD(nd, float, 0x14) + ACTOR_FIELD(nd, float, 0x18)) * 0.5f;
        }
        sx2 = sz + sz;
        side.x = sx2;
        side.z = sx;
        plus.x = bx + side.x;
        plus.z = bz + sx;
        side.y = 0.0f;
        minus.x = bx - side.x;
        plus.y = boss_pos.y + side.y;
        minus.y = boss_pos.y - side.y;
        minus.z = bz - sx;
        d_right = (plus.x - tx) * (plus.x - tx) + (plus.z - tz) * (plus.z - tz);
        d_left = (minus.x - tx) * (minus.x - tx) + (minus.z - tz) * (minus.z - tz);
    }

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
    /* the original writes its step copies to memory and reloads them (three stores, three reloads each way): the
     * volatile stores below keep the unit copies from being folded away. `dst` is the base the original reloads
     * through (0(v0), 4(v0), 8(v0)) and later reads step.y/step.z with, so it has to outlive this block. */
    {
        RwV3d *dst;
        float vx = step.x;
        float vy = step.y;
        float vz = step.z;
        asm volatile("" ::: "memory");   /* nudge: the three step loads, then the unit stores, as the original */
        *(volatile float *)&unit.x = vx;
        *(volatile float *)&unit.y = vy;
        *(volatile float *)&unit.z = vz;
        asm volatile("" ::: "memory");   /* nudge: keeps dst's addiu after the three unit stores */
        dst = &step;
        dst->x = unit.x;
        dst->y = unit.y;
        dst->z = unit.z;
    boss_vu0_normalize_in_place(&step);
    /* the original's per-component copies: step.x is read from its stack slot, step.y and step.z through dst (the
     * original's 4(v0)/8(v0)); each unit copy is followed by that component's product, which writes the register
     * the loaded value had (x through sgx, whose store waits for unit.z, the order the original's scheduler gives).
     * The candidate point is written to step first and copied into candidate_far for the call, which is the order
     * the original's six stores at +0x46c to +0x47c come in. */
    {
        float sx;
        float sy;
        float sz;
        float sgx;
        sx = step.x;
        unit.x = sx;
        sy = dst->y;
        unit.y = sy;
        sz = dst->z;
        sgx = rad * sx;
        unit.z = sz;
        scaled.x = sgx;
        scaled.y = rad * sy;
        scaled.z = rad * sz;
        step.x = point.x + scaled.x;
        candidate_far.x = step.x;
        step.y = point.y + scaled.y;
        candidate_far.y = step.y;
        step.z = point.z + scaled.z;
        candidate_far.z = step.z;
    }
    }
    if (run)
        path_step_run((Actor *)creature, (PathNode *)&candidate_far, 1.0f);
    else
        path_step_walk((Actor *)creature, &candidate_far, 1.0f);
    if (use_path)
        return 0;
    return speed <= boss_vu0_distance_slots(&boss_pos, &target_pos, &step, &scaled);
}
