/* body_collide_walls 0x1a63b0: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since its frame is
 * scoped 16-byte vectors, points of the floor plan are two-float vectors with inline helpers, and the actor's flags
 * are tested as bits, and it is built as C++).
 * A body's move across the floor this update (start -> pos) against the walls near it (the port's findings.md, "Wall
 * sweep"): a sweep through the world to the actor's point, then the end pushed out of the walls in steps of 0.75 x
 * radius along the move, the remainder last. If the straight path to the pushed-out end crosses a wall, the body
 * goes back to its start and keeps its slide. Flags2 bits say whether it met a wall and whether it then moved under
 * 0.01. */
#define BUILT_AS_CXX
#include "attach.h"
#include "body.h"
#include "collision.h"
#include "system.h"
#include "maths.h"
#include "renderware.h"

/* the original reaches these gp-relative: this file's own data (OWN; scripts/own_fix.py, 2026-11-21) */
OWN(0x410288, int body_walls_ready);

#define MOVE_MIN 1e-6          /* squared, and the moved distance (doubles, verified) */
#define SLIDE_MIN 0.0001f
#define STUCK_UNDER 0.01f
#define PUSH_STEP 0.75f        /* x the radius (verified) */
#define SLIDE_UPDATES 10

/* A vector as the original keeps one: 16 bytes, the last word unused (inferred: the frame's slots, the actor's fields). */
typedef struct { RwV3d v; float unused; } __attribute__((aligned(16))) PaddedVec;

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

static __inline__ void add_vec3(RwV3d *dst, RwV3d *a, RwV3d *b)
{
    float x = a->x + b->x;
    float y = a->y + b->y;
    float z = a->z + b->z;

    dst->x = x;
    dst->y = y;
    dst->z = z;
}

/* A point of the floor plan (x and z), kept as a vector is: 16 bytes. */
typedef struct { RwV2d v; float unused[2]; } __attribute__((aligned(16))) PaddedV2;

static __inline__ void flat_of(RwV2d *o, RwV3d *v)
{
    float x = v->x;
    float y = v->z;

    o->x = x;
    o->y = y;
}

static __inline__ void sub_vec2(RwV2d *o, RwV2d *a, RwV2d *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;

    o->x = x;
    o->y = y;
}

static __inline__ void add_vec2(RwV2d *o, RwV2d *a, RwV2d *b)
{
    float x = a->x + b->x;
    float y = a->y + b->y;

    o->x = x;
    o->y = y;
}

static __inline__ void scale_vec2(RwV2d *o, RwV2d *v, float k)
{
    float x = v->x * k;
    float y = v->y * k;

    o->x = x;
    o->y = y;
}

static __inline__ void scale_vec2k(RwV2d *o, RwV2d *v, float k)
{
    float x = k * v->x;
    float y = k * v->y;

    o->x = x;
    o->y = y;
}

/* A circle on the floor plan, as collision_push_out_of_walls takes it (collision.h: XzCircle). */
typedef struct { RwV2d centre; float radius; } __attribute__((aligned(16))) Circle;

/* The distance between two points, each copied first. */
static __inline__ float point_distance(RwV3d *p, RwV3d *q)
{
    RwV3d a;
    RwV3d b;

    copy_vec3(&a, p);
    copy_vec3(&b, q);
    return vec3_distance_inline(&a, &b);
}

/* o = the up axis of the actor's matrix, or of what it is attached to. */
static __inline__ void actor_up(RwV3d *o, Actor *a)
{
    if (a->attach)
        copy_vec3(o, &path_point_position(a->attach)->up);
    else
        copy_vec3(o, &a->up);
}

/* The actor's two flag words (+0x08 and +0x0c) as the bits this function tests together (verified: one 64-bit load). */
typedef struct {
    unsigned long bit_0 : 1;
    unsigned long unknown_1 : 16;   /* bits 1 to 16 of the flag words: not tested here (verified: no use found) */
    unsigned long bit_17 : 1;
    unsigned long unknown_18 : 7;   /* bits 18 to 24: not tested here (verified: no use found) */
    unsigned long moved : 1;     /* ACTOR_MOVED */
    unsigned long unknown_26 : 38;  /* bits 26 to 63: not tested here (verified: no use found) */
} FlagBits;
#define FLAG_BITS(a) ((FlagBits *)&(a)->flags)

void body_collide_walls(Body *b)
{
    PaddedV2 d;
    float len;
    float left;

    b->travel = b->travel_start;
    if (!FLAG_BITS(b->actor)->moved || FLAG_BITS(b->actor)->bit_0 || FLAG_BITS(b->actor)->bit_17) {
        b->actor->flags2 &= ~(ACTOR2_MET_WALL | ACTOR2_WALL_STUCK);
        return;
    }
    {
        PaddedV2 to;
        PaddedV2 from;

        flat_of(&to.v, &b->pos);
        flat_of(&from.v, &b->start);
        sub_vec2(&d.v, &to.v, &from.v);
    }
    left = d.v.x * d.v.x + d.v.y * d.v.y;
    if ((double)left < MOVE_MIN) {
        b->actor->flags2 &= ~(ACTOR2_MET_WALL | ACTOR2_WALL_STUCK);
        return;
    }
    len = vu0_sqrt(left);
    left = len;
    b->travel += left;
    if (!body_walls_ready) {
        wall_list_init(&body_walls);
        body_walls_ready = 1;
    }
    wall_list_clear(&body_walls);
    {
        float radius = body_radius(b->actor);
        PaddedVec from;
        PaddedVec unused;      /* the original's frame leaves these 16 bytes */
        PaddedVec up;
        int walls;
        int hit;
        float y;
        float top;
        float moved;

        collision_gather_wall_segments(b->actor, &b->pos, &body_walls, b->step, radius + len);
        walls = body_walls.count;
        add_vec3(&from.v, &b->frame->pos, &b->offset);
        y = b->pos.y;
        actor_up(&up.v, b->actor);
        if (0.0f < up.v.y)
            top = y + b->step;
        else
            top = y - b->step;
        moved = 0.0f;
        hit = collision_sweep_world(&from.v, &body_walls, &up.v, b->sweep_flag != 0, b->travel, y, top);
        if (body_walls.count > 0) {
            float step = radius * PUSH_STEP;
            Circle c;

            copy_vec3(&b->actor->wall_point, &up.v);
            scale_vec2(&d.v, &d.v, 1.0f / len);
            {
                PaddedV2 start;

                flat_of(&start.v, &b->start);
                c.centre = start.v;
            }
            c.radius = radius;
            while (0.0f < left) {
                if (step < left) {
                    PaddedV2 s;

                    scale_vec2k(&s.v, &d.v, step);
                    add_vec2(&c.centre, &c.centre, &s.v);
                } else {
                    PaddedV2 s;

                    scale_vec2k(&s.v, &d.v, left);
                    add_vec2(&c.centre, &c.centre, &s.v);
                }
                left -= step;
                collision_push_out_of_walls((XzCircle *)&c, &body_walls);
            }
            {
                PaddedV2 push;
                PaddedVec saved;
                PaddedV2 at;
                int count;

                copy_vec3(&saved.v, &b->slide);
                count = b->slide_count;
                flat_of(&at.v, &b->pos);
                sub_vec2(&push.v, &c.centre, &at.v);
                moved = sqrtf(push.v.x * push.v.x + push.v.y * push.v.y);
                if (SLIDE_MIN < moved) {
                    {
                        PaddedVec way;

                        set_vec3(&way.v, push.v.x, 0.0f, push.v.y);
                        copy_vec3(&b->slide, &way.v);
                        b->slide_count = SLIDE_UPDATES;
                        b->pos.x = c.centre.x;
                        b->pos.z = c.centre.y;
                        b->slide.x /= moved;
                        b->slide.z /= moved;
                        {
                            int i;

                            for (i = 0; i < walls; i++) {
                                PaddedV2 p;
                                PaddedV2 q;

                                flat_of(&p.v, &b->pos);
                                flat_of(&q.v, &b->start);
                                if (segment_cross_2d((RwV3d *)&body_walls.seg[i].ax, (RwV3d *)&body_walls.seg[i].bx, (RwV3d *)&p, (RwV3d *)&q,
                                                     (float *)&at)) {
                                    b->slide_count = count;
                                    copy_vec3(&b->pos, &b->start);
                                    moved = 0.0f;
                                    copy_vec3(&b->slide, &saved.v);
                                    if (count > 0)
                                        b->slide_count = count - 1;
                                    break;
                                }
                            }
                        }
                    }
                } else {
                    moved = 0.0f;
                    if (b->slide_count > 0)
                        b->slide_count--;
                }
            }
        }
        if ((double)moved > MOVE_MIN && hit) {
            b->actor->flags2 |= ACTOR2_MET_WALL;
            if (point_distance(&b->pos, &b->start) < STUCK_UNDER)
                b->actor->flags2 |= ACTOR2_WALL_STUCK;
            else
                b->actor->flags2 &= ~ACTOR2_WALL_STUCK;
        } else {
            b->actor->flags2 &= ~ACTOR2_MET_WALL;
            b->actor->flags2 &= ~ACTOR2_WALL_STUCK;
        }
    }
}
