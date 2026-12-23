/* START FILE, not src/: boss5c_attack 287 words off, ours 479 words, original 480 (2026-12-23; src/ is 363 off).
 * The original's scopes and inline helpers; the slots match up to the world trace. Left: where boss.y takes its 0.5, the
 * order toward's x and z are read, and block's pointer (s5 in the original). */
/* boss5c_attack 0x10f2d0: UNCHECKED (match_check.py: NO MATCH, 363 words differ, ours 475 words, original 480; the
 * phase-3 component loads and products sit in other float registers, the z sum in $f20 where the original has $f0,
 * and its END.x scratch store goes through $f0 instead of straight from the x sum; the trace block puts the BOSS.y
 * store before the a1/a2 argument moves and delays START.z; 2026-11-20: its six register pins and six empty asms
 * dropped by the owner's rule of 2026-11-19 (30 words off with them)).
 * The strike of boss 0x5c, run each update by boss5c_update in phases 3 and 4
 * (the port's note, inferred). Works out the flat unit direction to the
 * player and the boss's own forward axis (read through its attach record's
 * matrix when it has one), and asks the player message 113 (answer in a
 * local). Its aim is the forward axis, or in phase 3 the forward axis x 15
 * plus the direction to the player; flattened (y = 0) and made a unit vector
 * on VU0. Its reach is the armour record's word +8 (x 1.5 outside phase 3)
 * plus the body radius. It traces a ray 0.5 above the boss along the aim:
 * on a world hit it stops a radius short of the hit and reflects the aim in
 * the surface; else a segment query (limit 2.0, mode 26) for an actor other
 * than the player turns the aim round, and the boss moves one reach along it.
 * It then follows the player's position (last_pos), sets the body there, faces
 * along the aim (matrix_from_direction, flags2 0x40000) and, if the player's
 * answer was 0: within 2.0 of the player hits it twice (message 10: {1, 12, 0}
 * then the armour's word +0xa4 x 100 + 0.5 as damage), raises
 * boss5c_timer to 1.5 at least and goes to phase 4; in phase 3 within 3.0 and
 * facing the player (dot > 0.99) sets phase 4 and boss5c_timer to
 * 4.5 / (1.5 x reach x 30) (inferred). */
#include "creature_update.h"
#include "camera_actor.h"
#include "collision.h"
#include "attach.h"
#include "gameplay.h"
#include "player.h"
#include "body.h"
#include "maths.h"

static __inline__ void copy_vec3(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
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

static __inline__ void neg_vec3(RwV3d *dst, RwV3d *src)
{
    dst->x = -src->x;
    dst->y = -src->y;
    dst->z = -src->z;
}

/* o = v x k + w, worked out in a vector of its own. */
static __inline__ void set_scale_add(RwV3d *o, RwV3d *v, float k, RwV3d *w)
{
    RwV3d r;
    RwV3d p;

    scale_vec3(&p, v, k);
    add_vec3(&r, &p, w);
    copy_vec3(o, &r);
}

/* o = p + v x k. */
static __inline__ void point_along(RwV3d *o, RwV3d *p, RwV3d *v, float k)
{
    RwV3d d;

    scale_vec3(&d, v, k);
    add_vec3(o, p, &d);
}

/* o = p - v x k. */
static __inline__ void back_along(RwV3d *o, RwV3d *p, RwV3d *v, float k)
{
    RwV3d d;

    scale_vec3(&d, v, k);
    sub_vec3(o, p, &d);
}

/* o += v x k. */
static __inline__ void add_scaled(RwV3d *o, RwV3d *v, float k)
{
    RwV3d p;

    scale_vec3(&p, v, k);
    add_vec3(o, o, &p);
}

/* Whether the world stops the way from one point to another; the aim is then turned off the surface hit. The point
 * short of the hit is worked out and not used, as in the original (verified: its words). */
static __inline__ int bounce_off_world(RwV3d *from, RwV3d *to, RwV3d *aim, float radius, RwV3d *point, RwV3d *normal)
{
    int hit;

    {
        RwV3d a;
        RwV3d b;

        copy_vec3(&a, from);
        copy_vec3(&b, to);
        hit = collision_trace_ray_surface(&a, &b, point, normal, 0, 0, 0, -1);
    }
    if (hit) {
        RwV3d back;

        back_along(&back, point, aim, radius);
        {
            RwV3d turned;
            RwV3d a;
            RwV3d b;

            copy_vec3(&a, normal);
            copy_vec3(&b, aim);
            vec3_reflect(&turned, &a, &b);
            copy_vec3(aim, &turned);
        }
    }
    return hit;
}

/* v = -v, worked out in a vector of its own. */
static __inline__ void turn_back(RwV3d *v)
{
    RwV3d r;

    neg_vec3(&r, v);
    copy_vec3(v, &r);
}

/* The distance between two points, each copied first. */
static __inline__ float point_distance(RwV3d *p, RwV3d *q)
{
    RwV3d a;
    RwV3d b;

    copy_vec3(&a, p);
    copy_vec3(&b, q);
    return vec3_distance_inline(&a, &b);
}

void boss5c_attack(Creature *creature)
{
    Actor *self = (Actor *)creature;
    char *block;
    RwV3d boss;
    RwV3d player;
    RwV3d toward;   /* the flat unit direction to the player */
    int answer;

    copy_vec3(&boss, creature->attach ? actor_target_position(creature->attach) : &creature->pos);
    copy_vec3(&player, controlled_actor->attach ? actor_target_position(controlled_actor->attach) : &controlled_actor->pos);
    block = ACTOR_DATA(creature);
    toward.z = player.z - boss.z;
    toward.y = 0.0f;
    toward.x = player.x - boss.x;
    vec3_normalize_inline(&toward);
    {
        RwV3d forward;
        RwV3d aim;      /* flat */
        float reach, radius, dist;

        if (creature->attach)
            copy_vec3(&forward, &((RwMatrix *)path_point_position(creature->attach))->at);
        else
            copy_vec3(&forward, &self->forward);
        actor_send_message(controlled_actor, self, MSG_IS_DOWN, (int)&answer, 0);
        if (*(int *)(block + 0xf0) == 3) {
            set_scale_add(&aim, &forward, 15.0f, &toward);
            aim.y = 0.0f;
            vec3_normalize_inline(&aim);
            reach = creature->armor->field_08;
        } else {
            copy_vec3(&aim, &forward);
            aim.y = 0.0f;
            vec3_normalize_inline(&aim);
            reach = creature->armor->field_08 * 1.5f;
        }
        boss.y += 0.5f;
        radius = body_radius(self);
        {
            RwV3d end;

            point_along(&end, &boss, &aim, reach + radius);
            {
                RwV3d point;
                RwV3d normal;

                if (!bounce_off_world(&boss, &end, &aim, radius, &point, &normal)) {
                    RwV3d where;
                    Actor *found = actor_segment_query(self, &boss, &end, &where, 26, 2.0f);

                    if (found && found != controlled_actor)
                        turn_back(&aim);
                    add_scaled(&boss, &aim, reach);
                }
                copy_vec3(&self->last_pos, creature->attach ? actor_target_position(creature->attach) : &creature->pos);
                boss.y = self->last_pos.y;
                actor_set_body_position(self, &boss);
                self->flags2 |= 0x40000;
                {
                    RwMatrix m;

                    matrix_from_direction(&m, &aim);
                    copy_vec3(&self->right, &m.right);
                    copy_vec3(&self->up, &m.up);
                    copy_vec3(&self->forward, &m.at);
                    dist = point_distance(&boss, &player);
                    if (answer)
                        return;
                    if (dist < 2.0f) {
                        int hit[3];

                        hit[0] = 1;
                        hit[1] = 12;
                        hit[2] = 0;
                        actor_send_message(controlled_actor, self, MSG_HIT, (int)hit, 0);
                        hit[0] = (int)(*(float *)(block + 0xa4) * 100.0f + 0.5f);
                        hit[1] = 0;
                        hit[2] = 0;
                        actor_send_message(controlled_actor, self, MSG_HIT, (int)hit, 0);
                        if (boss5c_timer < 1.5f)
                            boss5c_timer = 1.5f;
                        *(int *)(block + 0xf0) = 4;
                    } else if (*(int *)(block + 0xf0) == 3 && dist < 3.0f) {
                        if (toward.x * forward.x + toward.y * forward.y + toward.z * forward.z > 0.99f) {
                            *(int *)(block + 0xf0) = 4;
                            boss5c_timer = 4.5f / (reach * 1.5f * 30.0f);
                        }
                    }
                }
            }
        }
    }
}
