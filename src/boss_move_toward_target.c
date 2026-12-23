/* boss_move_toward_target 0x107860: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since the
 * vectors go through inline copy, add, subtract and scale helpers and maths.h's inline VU0 ones: the choice of side
 * is an inline helper with one temporary, and two scratch vectors serve the last sum and then the distance).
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
#include "maths.h"

OWN(0x40f56c, Actor *boss_nearest_target);

static __inline__ void copy_vec3(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void set_vec3(RwV3d *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void sub_vec3(RwV3d *dst, RwV3d *a, RwV3d *b)
{
    dst->x = a->x - b->x;
    dst->y = a->y - b->y;
    dst->z = a->z - b->z;
}

static __inline__ void scale_vec3(RwV3d *dst, RwV3d *v, float k)
{
    dst->x = k * v->x;
    dst->y = k * v->y;
    dst->z = k * v->z;
}

static __inline__ void add_vec3(RwV3d *dst, RwV3d *a, RwV3d *b)
{
    dst->x = a->x + b->x;
    dst->y = a->y + b->y;
    dst->z = a->z + b->z;
}

/* o = the direction from the point to `a` when `first` is set, to `b` otherwise. */
static __inline__ void direction_to_either(RwV3d *o, RwV3d *point, RwV3d *a, RwV3d *b, int first)
{
    RwV3d d;

    if (first)
        sub_vec3(&d, a, point);
    else
        sub_vec3(&d, b, point);
    copy_vec3(o, &d);
}

int boss_move_toward_target(Creature *creature, int use_path, int avoid, int run, float speed, Actor *target)
{
    RwV3d point;
    RwV3d boss_pos;
    RwV3d target_pos;
    RwV3d dir;
    RwV3d far_point;
    float rad;
    float d_left, d_right;

    if (!target)
        target = creature->target;
    if (line_of_sight((Actor *)creature, target, 0, 0) && use_path) {
        copy_vec3(&point, target->attach ? actor_target_position(target->attach) : &target->pos);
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
    copy_vec3(&point, boss_nearest_target->attach ? actor_target_position(boss_nearest_target->attach) : &boss_nearest_target->pos);
    copy_vec3(&boss_pos, creature->attach ? actor_target_position(creature->attach) : &creature->pos);
    copy_vec3(&target_pos, target->attach ? actor_target_position(target->attach) : &target->pos);
    target_pos.y = point.y;
    boss_pos.y = point.y;   /* all three on the nearest actor's height: only the ground plane counts */
    sub_vec3(&dir, &boss_pos, &point);
    vec3_normalize_inline(&dir);
    {
        /* the nearest target's own +0x17c and +0x180 words, read off its data block */
        char *nearest = ACTOR_DATA(boss_nearest_target);

        rad = (ACTOR_FIELD(nearest, float, 0x14) + ACTOR_FIELD(nearest, float, 0x18)) * 0.5f;
    }
    {
        RwV3d side;   /* across the line from the nearest actor, two long */
        RwV3d plus;
        RwV3d minus;

        side.x = 2.0f * dir.z;
        side.y = 0.0f;
        side.z = -2.0f * dir.x;
        add_vec3(&plus, &boss_pos, &side);
        sub_vec3(&minus, &boss_pos, &side);
        d_right = (plus.x - target_pos.x) * (plus.x - target_pos.x) + (plus.z - target_pos.z) * (plus.z - target_pos.z);
        d_left = (minus.x - target_pos.x) * (minus.x - target_pos.x) + (minus.z - target_pos.z) * (minus.z - target_pos.z);
        if (d_right < d_left)
            direction_to_either(&dir, &point, &plus, &minus, use_path);
        else
            direction_to_either(&dir, &point, &minus, &plus, use_path);
    }
    vec3_normalize_inline(&dir);
    {
        RwV3d a;
        RwV3d b;

        scale_vec3(&b, &dir, rad);
        add_vec3(&a, &point, &b);
        copy_vec3(&far_point, &a);
        if (run)
            path_step_run((Actor *)creature, (PathNode *)&far_point, 1.0f);
        else
            path_step_walk((Actor *)creature, &far_point, 1.0f);
        if (use_path)
            return 0;
        copy_vec3(&a, &boss_pos);
        copy_vec3(&b, &target_pos);
        return speed <= vec3_distance_inline(&a, &b);
    }
}
