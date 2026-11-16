/* boss_move_toward_target 0x107860: UNCHECKED (match_check.py: NO MATCH, 215 words differ, ours 318 words,
 * original 352; the first 0xf0 bytes match, the avoidance arithmetic is scheduled differently and the original has
 * temporaries ours lacks).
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
    boss_pos.y = point.y;   /* all three on the nearest actor's height: only the ground plane counts */
    target_pos.y = point.y;
    unit.x = boss_pos.x - point.x;
    unit.y = boss_pos.y - point.y;
    unit.z = boss_pos.z - point.z;
    side.x = unit.x; side.y = unit.y; side.z = unit.z;
    boss_vu0_normalize_in_place(&side);
    unit.x = side.x; unit.y = side.y; unit.z = side.z;
    side.x = unit.z + unit.z;
    side.y = 0.0f;
    side.z = unit.x * -2.0f;
    plus.x = boss_pos.x + side.x; plus.y = boss_pos.y + side.y; plus.z = boss_pos.z + side.z;
    minus.x = boss_pos.x - side.x; minus.y = boss_pos.y - side.y; minus.z = boss_pos.z - side.z;
    rad = (ACTOR_FIELD(boss_nearest_target, float, 0x17c) + ACTOR_FIELD(boss_nearest_target, float, 0x180)) * 0.5f;
    d_left = (minus.x - target_pos.x) * (minus.x - target_pos.x) + (minus.z - target_pos.z) * (minus.z - target_pos.z);
    d_right = (plus.x - target_pos.x) * (plus.x - target_pos.x) + (plus.z - target_pos.z) * (plus.z - target_pos.z);
    if (d_right < d_left ? use_path : !use_path) {
        step.x = plus.x - point.x; step.y = plus.y - point.y; step.z = plus.z - point.z;
    } else {
        step.x = minus.x - point.x; step.y = minus.y - point.y; step.z = minus.z - point.z;
    }
    boss_vu0_normalize_in_place(&step);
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
    return speed <= vu0_distance(&boss_pos, &target_pos);
}
