/* beam_update_all 0x1c5a28: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since its points are
 * 16-byte vectors, each vertex is set by do-while macros that find the beam again, one width, u and v serve all
 * three parts, and the square's corners are worked out in the original's order, and it is built as C++).
 * One update of the 32 beams (800 bytes each at 0x38c4c0). A live beam (life, +0x60) loses one update, moves its
 * texture phase (the phase at +0x58 by the record's scroll (+0x5c) / 30, wrapped into 0 to 1) and adds its fade
 * (+0x88) to its alpha (+0x74): an alpha of 0 or less ends the beam, one above 255 is held at 255. It then writes
 * the 18 vertices of its draw (+0x8c, SparkVertex): a camera-facing square at each end of the beam, its corners
 * start_width (or end_width, +0x10 and +0x30) along the view's right and up axes out, only when the record's +0x40
 * word is set, then the body between them, `repeat` (+0x54) wide, each end's width direction the cross of the beam
 * axis with the vector from the camera eye to that end, its u from the phase on to the phase plus the beam's length
 * and its v from the row (+0x50) to the row + 0.5. A square's texture coordinates run over 0 to 0.25 (the far end's
 * starting at its +0x34 word, with its +0x38 word as the v base); the vertices are 12 for the two caps then 6 for
 * the body (verified from the words: the twelve start at +0x8c, the six at +0x23c, which is what beam_draw_all
 * draws, 12 then 6 as triangle lists). */
#define BUILT_AS_CXX
#include "fx.h"
#include "camera.h"
#include "sound.h"
#include "maths.h"

/* A vector as the original keeps one: 16 bytes, the last word unused (inferred: the frame's slots, the actor's fields). */
typedef struct { RwV3d v; float unused; } __attribute__((aligned(16))) PaddedVec;

static __inline__ void copy_vec3(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void set_vec3(RwV3d *dst, float x, float y, float z)
{
    dst->x = x;
    dst->y = y;
    dst->z = z;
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

static __inline__ void cross_vec3(RwV3d *dst, RwV3d *a, RwV3d *b)
{
    float x = a->y * b->z - a->z * b->y;
    float y = a->z * b->x - a->x * b->z;
    float z = a->x * b->y - a->y * b->x;

    dst->x = x;
    dst->y = y;
    dst->z = z;
}

/* A vertex's colour from the beam's four floats. */
#define SET_COLOUR(dst) \
    do { \
        unsigned char *to = (dst); \
        Beam *b = &beams[i]; \
        to[0] = (unsigned char)(int)b->colour[0]; \
        to[1] = (unsigned char)(int)b->colour[1]; \
        to[2] = (unsigned char)(int)b->colour[2]; \
        to[3] = (unsigned char)(int)b->colour[3]; \
    } while (0)

/* Stores the sum of two points through the scratch vector t. */
#define SET_SUM(o, a, b, t) \
    do { \
        add_vec3(&(t), a, b); \
        (o) = (t); \
    } while (0)

/* The four corners of a square w to each side of its middle, along the view's right and up axes. */
#define SET_CORNERS(w) \
    { \
        width = (w); \
        float back = -width; \
        set_vec3(&corners[1].v, back * RIGHT(0) - width * UP(0), back * RIGHT(1) - width * UP(1), back * RIGHT(2) - width * UP(2)); \
        set_vec3(&corners[0].v, back * RIGHT(0) + width * UP(0), back * RIGHT(1) + width * UP(1), back * RIGHT(2) + width * UP(2)); \
        set_vec3(&corners[2].v, width * RIGHT(0) - width * UP(0), width * RIGHT(1) - width * UP(1), width * RIGHT(2) - width * UP(2)); \
        set_vec3(&corners[3].v, width * RIGHT(0) + width * UP(0), width * RIGHT(1) + width * UP(1), width * RIGHT(2) + width * UP(2)); \
    }
#define RIGHT(n) view[(n) * 4 + 0]
#define UP(n) view[(n) * 4 + 1]

void beam_update_all(void)
{
    int i;
    float *view = &game_camera.view[0][0];

    for (i = 0; i < 32; i++) {
        PaddedVec corners[4];
        PaddedVec unused[2];         /* never used: the original leaves these 32 bytes */
        PaddedVec base;
        PaddedVec work;
        SparkVertex *vertex;
        float width;                 /* the start's, then the end's, then the body's */
        float cell;                  /* a cell of the particle sheet is a quarter of it */
        float u;
        float v;
        Beam *beam = &beams[i];

        if (beam->life <= 0)
            continue;
        beam->life--;
        beam->phase += beam->scroll * (1.0f / 30.0f);
        if (beam->phase > 1.0f)
            beam->phase = beam->phase - (int)beam->phase;
        else if (beam->phase < 0.0f)
            beam->phase = 1.0f - (beam->phase - (int)beam->phase);
        Beam *self = &beams[i];
        self->colour[3] += self->fade;
        if (self->colour[3] <= 0.0f) {
            self->life = 0;
            continue;
        }
        if (self->colour[3] > 255.0f)
            self->colour[3] = 255.0f;
        SET_CORNERS(self->start_width)
        copy_vec3(&base.v, &self->start);
        if (self->wide) {
            vertex = &beams[i].vertices[0];
            cell = 0.25f;
            SET_COLOUR(vertex->colour);
            vertex->u = 0.0f;
            vertex->v = 0.0f;
            SET_SUM(vertex->position, &corners[1].v, &base.v, work.v);
            vertex++;
            SET_COLOUR(vertex->colour);
            vertex->u = cell;
            vertex->v = 0.0f;
            SET_SUM(vertex->position, &corners[2].v, &base.v, work.v);
            vertex++;
            SET_COLOUR(vertex->colour);
            vertex->u = 0.0f;
            vertex->v = cell;
            SET_SUM(vertex->position, &corners[0].v, &base.v, work.v);
            vertex++;
            SET_COLOUR(vertex->colour);
            vertex->u = cell;
            vertex->v = 0.0f;
            SET_SUM(vertex->position, &corners[2].v, &base.v, work.v);
            vertex++;
            SET_COLOUR(vertex->colour);
            vertex->u = cell;
            vertex->v = cell;
            SET_SUM(vertex->position, &corners[3].v, &base.v, work.v);
            vertex++;
            SET_COLOUR(vertex->colour);
            vertex->u = 0.0f;
            vertex->v = cell;
            SET_SUM(vertex->position, &corners[0].v, &base.v, work.v);

            {
                Beam *b = &beams[i];
                SET_CORNERS(b->end_width)
            }
            vertex = &beams[i].vertices[6];
            Beam *b2 = &beams[i];
            copy_vec3(&base.v, &beams[i].end);
            u = b2->quarter_b;
            v = b2->cap_v;
            SET_COLOUR(vertex->colour);
            cell = 0.25f;
            vertex->u = u;
            vertex->v = v;
            SET_SUM(vertex->position, &corners[1].v, &base.v, work.v);
            vertex++;
            SET_COLOUR(vertex->colour);
            vertex->u = u + cell;
            vertex->v = v;
            SET_SUM(vertex->position, &corners[2].v, &base.v, work.v);
            vertex++;
            SET_COLOUR(vertex->colour);
            vertex->u = u;
            vertex->v = v + cell;
            SET_SUM(vertex->position, &corners[0].v, &base.v, work.v);
            vertex++;
            SET_COLOUR(vertex->colour);
            vertex->u = u + cell;
            vertex->v = v;
            SET_SUM(vertex->position, &corners[2].v, &base.v, work.v);
            vertex++;
            SET_COLOUR(vertex->colour);
            vertex->u = u + cell;
            vertex->v = v + cell;
            SET_SUM(vertex->position, &corners[3].v, &base.v, work.v);
            vertex++;
            SET_COLOUR(vertex->colour);
            vertex->u = u;
            vertex->v = v + cell;
            SET_SUM(vertex->position, &corners[0].v, &base.v, work.v);

        }
        PaddedVec axis;
        sub_vec3(&axis.v, &beams[i].end, &self->start);
        PaddedVec middle;
        {
            PaddedVec sum;
            add_vec3(&sum.v, &self->start, &beams[i].end);
            scale_vec3(&middle.v, &sum.v, 0.5f);
        }
        PaddedVec to_start;
        {
            PaddedVec eye;
            camera_eye_position(&eye.v, &game_camera);
            sub_vec3(&to_start.v, &self->start, &eye.v);
        }
        PaddedVec to_end;
        {
            PaddedVec eye;
            camera_eye_position(&eye.v, &game_camera);
            sub_vec3(&to_end.v, &beams[i].end, &eye.v);
        }
        PaddedVec across_start;
        PaddedVec across_end;
        cross_vec3(&across_start.v, &axis.v, &to_start.v);
        vec3_normalize_inline(&across_start.v);
        cross_vec3(&across_end.v, &axis.v, &to_end.v);
        vec3_normalize_inline(&across_end.v);
        PaddedVec side_start;
        PaddedVec back_start;
        PaddedVec side_end;
        PaddedVec back_end;
        width = self->repeat;
        times_vec3(&side_start.v, &across_start.v, width);
        neg_vec3(&back_start.v, &side_start.v);
        times_vec3(&side_end.v, &across_end.v, width);
        neg_vec3(&back_end.v, &side_end.v);
        vertex = &beams[i].vertices[12];
        u = self->phase;
        v = self->row;
        PaddedVec start;
        PaddedVec end;
        copy_vec3(&start.v, &self->start);
        copy_vec3(&end.v, &beams[i].end);
        float length;
        {
            PaddedVec p;
            PaddedVec q;
            copy_vec3(&p.v, &start.v);
            copy_vec3(&q.v, &end.v);
            length = vec3_distance_inline(&p.v, &q.v);
        }
        SET_COLOUR(vertex->colour);
        vertex->u = u;
        vertex->v = v;
        SET_SUM(vertex->position, &side_start.v, &start.v, work.v);
        vertex++;
        SET_COLOUR(vertex->colour);
        vertex->u = u + length;
        vertex->v = v;
        SET_SUM(vertex->position, &side_end.v, &end.v, work.v);
        vertex++;
        SET_COLOUR(vertex->colour);
        vertex->u = u;
        vertex->v = v + 0.5f;
        SET_SUM(vertex->position, &back_start.v, &start.v, work.v);
        vertex++;
        SET_COLOUR(vertex->colour);
        vertex->u = u + length;
        vertex->v = v;
        SET_SUM(vertex->position, &side_end.v, &end.v, work.v);
        vertex++;
        SET_COLOUR(vertex->colour);
        vertex->u = u + length;
        vertex->v = v + 0.5f;
        SET_SUM(vertex->position, &back_end.v, &end.v, work.v);
        vertex++;
        SET_COLOUR(vertex->colour);
        vertex->u = u;
        vertex->v = v + 0.5f;
        SET_SUM(vertex->position, &back_start.v, &start.v, work.v);
    }
}
