/* shot_smoke_streak 0x1df3f8: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since its corners and
 * velocities are worked out in 16-byte vectors, each vertex is set by do-while macros through a pointer that moves
 * on, and drift is a plain pointer, and it is built as C++).
 * Starts a smoke streak, a square of two triangles across `direction` (the corners at position + direction x 0.01
 * plus or minus two random perpendicular axes times `size`), textured from cell (u, v) of the particle sheet, that
 * the update then grows along its diagonals by growth / life per step. Takes the next of the slots 0x10 to 0x5f.
 * `drift`, when given, is added (over 30 x life) to every corner's velocity (verified). */
#define BUILT_AS_CXX
#include "ammo.h"
#include "fx.h"
#include "smoke_streak.h"
#include "system.h"
#include "bitmap.h"

/* the original reaches these gp-relative: this file's own data (OWN; scripts/own_fix.py, 2026-11-21) */
OWN(0x4107a4, int smoke_streak_next);

/* A vector as the original keeps one: 16 bytes, the last word unused (inferred: the frame's slots, the actor's fields). */
typedef struct { RwV3d v; float unused; } __attribute__((aligned(16))) PaddedVec;

static __inline__ void copy_vec3(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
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

static __inline__ void sub_vec3(RwV3d *dst, RwV3d *a, RwV3d *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    dst->x = x;
    dst->y = y;
    dst->z = z;
}

static __inline__ void neg_vec3(RwV3d *dst, RwV3d *v)
{
    float x = -v->x;
    float y = -v->y;
    float z = -v->z;

    dst->x = x;
    dst->y = y;
    dst->z = z;
}

static __inline__ void scale_vec3(RwV3d *dst, RwV3d *v, float k)
{
    float x = v->x * k;
    float y = v->y * k;
    float z = v->z * k;

    dst->x = x;
    dst->y = y;
    dst->z = z;
}

static __inline__ void times_vec3(RwV3d *dst, RwV3d *v, float k)
{
    float x = k * v->x;
    float y = k * v->y;
    float z = k * v->z;

    dst->x = x;
    dst->y = y;
    dst->z = z;
}

static __inline__ void grow_vec3(RwV3d *dst, RwV3d *v)
{
    dst->x += v->x;
    dst->y += v->y;
    dst->z += v->z;
}

/* A vertex keeps its colour blue first. */
#define SET_COLOUR(dst, src) \
    do { \
        unsigned char *to = (dst); \
        to[0] = (src)[2]; \
        to[1] = (src)[1]; \
        to[2] = (src)[0]; \
        to[3] = (src)[3]; \
    } while (0)

/* Stores a point through a copy of it (a macro, as RenderWare's vertex setters are: its do-while shows in the code). */
#define SET_POINT(o, p, t) \
    do { \
        copy_vec3(&(t), p); \
        (o) = (t); \
    } while (0)

void shot_smoke_streak(RwV3d *position, RwV3d *direction, unsigned char *colour, float size, float life, float delay,
                       float growth, float alpha_rate, float u, RwV3d *drift, float v)
{
    if (!bitmap_slots[1])
        return;
    /* The declarations further down follow the original's stack slots. */
    SmokeStreak *s = &smoke_streaks[smoke_streak_next];
    float step = 0.033333335f / life;
    growth *= step;
    PaddedVec a;
    PaddedVec b;
    PaddedVec centre;
    PaddedVec offset;

    s->texture = *(void **)bitmap_slots[1];
    *(RwRGBA *)s->colour = *(RwRGBA *)colour;
    s->alpha = (float)colour[3];
    s->alpha_rate = alpha_rate * 0.033333335f;
    s->active = 1;
    copy_vec3(&offset.v, direction);
    random_cross_axes(direction, &a.v, &b.v);
    PaddedVec across_a;          /* the two axes before they are scaled by size */
    PaddedVec across_b;
    PaddedVec low_low;           /* the four corners: along b (low is centre - b), then along a */
    PaddedVec low_high;
    PaddedVec high_high;
    PaddedVec high_low;
    PaddedVec work;
    copy_vec3(&across_a.v, &a.v);
    copy_vec3(&across_b.v, &b.v);
    scale_vec3(&a.v, &a.v, size);
    scale_vec3(&b.v, &b.v, size);
    scale_vec3(&offset.v, &offset.v, 0.01f);
    add_vec3(&centre.v, position, &offset.v);
    {
        PaddedVec side;

        sub_vec3(&side.v, &centre.v, &b.v);
        sub_vec3(&low_low.v, &side.v, &a.v);
    }
    {
        PaddedVec side;

        add_vec3(&side.v, &centre.v, &b.v);
        sub_vec3(&high_low.v, &side.v, &a.v);
    }
    {
        PaddedVec side;

        sub_vec3(&side.v, &centre.v, &b.v);
        add_vec3(&low_high.v, &side.v, &a.v);
    }
    {
        PaddedVec side;

        add_vec3(&side.v, &centre.v, &b.v);
        add_vec3(&high_high.v, &side.v, &a.v);
    }
    float cell = 0.25f;           /* a cell of the particle sheet is a quarter of it */
    s->quad = &smoke_streak_quads[smoke_streak_next];
    SmokeStreakVertex *vertex = s->quad->vertices;
    SmokeStreakVelocity *velocity = s->velocity;
    SET_COLOUR(vertex->colour, colour);
    vertex->u = u;
    vertex->v = v;
    SET_POINT(vertex->position, &low_high.v, work.v);
    vertex++;
    {
        PaddedVec way;
        PaddedVec back;

        neg_vec3(&back.v, &across_b.v);
        add_vec3(&way.v, &back.v, &across_a.v);
        times_vec3(&work.v, &way.v, growth);
        copy_vec3(&velocity->v, &work.v);
    }
    velocity++;
    SET_COLOUR(vertex->colour, colour);
    vertex->u = u + cell;
    vertex->v = v;
    SET_POINT(vertex->position, &high_high.v, work.v);
    vertex++;
    {
        PaddedVec way;

        add_vec3(&way.v, &across_b.v, &across_a.v);
        times_vec3(&work.v, &way.v, growth);
        copy_vec3(&velocity->v, &work.v);
    }
    velocity++;
    SET_COLOUR(vertex->colour, colour);
    vertex->u = u;
    vertex->v = v + cell;
    SET_POINT(vertex->position, &low_low.v, work.v);
    vertex++;
    {
        PaddedVec way;
        PaddedVec back;

        neg_vec3(&back.v, &across_b.v);
        sub_vec3(&way.v, &back.v, &across_a.v);
        times_vec3(&work.v, &way.v, growth);
        copy_vec3(&velocity->v, &work.v);
    }
    velocity++;
    SET_COLOUR(vertex->colour, colour);
    vertex->u = u + cell;
    vertex->v = v;
    SET_POINT(vertex->position, &high_high.v, work.v);
    vertex++;
    {
        PaddedVec way;

        add_vec3(&way.v, &across_b.v, &across_a.v);
        times_vec3(&work.v, &way.v, growth);
        copy_vec3(&velocity->v, &work.v);
    }
    velocity++;
    SET_COLOUR(vertex->colour, colour);
    vertex->u = u + cell;
    vertex->v = v + cell;
    SET_POINT(vertex->position, &high_low.v, work.v);
    vertex++;
    {
        PaddedVec way;

        sub_vec3(&way.v, &across_b.v, &across_a.v);
        times_vec3(&work.v, &way.v, growth);
        copy_vec3(&velocity->v, &work.v);
    }
    velocity++;
    SET_COLOUR(vertex->colour, colour);
    vertex->u = u;
    vertex->v = v + cell;
    SET_POINT(vertex->position, &low_low.v, work.v);
    vertex++;
    {
        PaddedVec way;
        PaddedVec back;

        neg_vec3(&back.v, &across_b.v);
        sub_vec3(&way.v, &back.v, &across_a.v);
        times_vec3(&work.v, &way.v, growth);
        copy_vec3(&velocity->v, &work.v);
    }
    velocity++;
    s->life = (int)(life * 30.0f + 0.5f);
    s->delay = (int)(delay * 30.0f + 0.5f);
    if (drift) {
        int i;

        velocity = s->velocity;
        times_vec3(&work.v, drift, step);
        for (i = 0; i < 6; i++)
            grow_vec3(&velocity[i].v, &work.v);
    }
    smoke_streak_next = smoke_streak_next > 0x5e ? 0x10 : smoke_streak_next + 1;
}
