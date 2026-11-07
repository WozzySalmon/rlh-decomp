/* spline.h: the spline search's walker (spline_walker_init 0x1d73b8 and
 * the helpers to 0x1d8ba0). Layout from the disassembly (verified) with
 * the port's crates/rlh-game/src/spline/search.rs for meanings. */
#ifndef SPLINE_H
#define SPLINE_H
#include "rlh.h"
#include "maths.h"

/* A spline: the point count, flags (bit 0 loops, only used from four
 * points), a pointer to the points (0x20 bytes each, position first). */
typedef struct Spline {
    unsigned short count;        /* +0x00 points (verified) */
    unsigned short flags;        /* +0x02 bit 0: looped (verified) */
    void *points;                /* +0x04 (verified) */
} Spline;

typedef struct ControlPoint { RwV3d pos; float pad; } ControlPoint;

typedef struct SplineWalker {
    Spline *spline;              /* +0x00 */
    char unknown_04[0x0c];
    ControlPoint control[4];     /* +0x10 the current segment's p0..p3 (verified) */
    float t;                     /* +0x50 share along the segment (verified) */
    int segment;                 /* +0x54 (verified) */
    int segments;                /* +0x58 count if looped, else count - 1 (verified) */
    int looped;                  /* +0x5c (verified) */
    RwV3d target;                /* +0x60 (verified) */
    float pad_6c;
    float radius;                /* +0x70 (verified) */
    float from;                  /* +0x74 the start parameter (verified) */
    float radius2;               /* +0x78 radius squared (verified) */
    int reached;                 /* +0x7c cleared on init (verified) */
} SplineWalker;

void spline_walker_init(SplineWalker *w, Spline *spline, RwV3d *target, float from, float radius);   /* 0x1d73b8 */
void spline_seek(SplineWalker *w, float param);          /* 0x1d6e00 */
void spline_seek_wrapped(SplineWalker *w, float param);
void spline_seek_clamped(SplineWalker *w, float param);
void spline_load_segment(SplineWalker *w);

/* Parts of spline_seek's address range that spline_load_segment jumps
 * into (verified: each starts with its own loads from a0). */
void spline_load_two_points(SplineWalker *w) AT(0x1d6e30);
void spline_load_looped(SplineWalker *w) AT(0x1d6e78);
void spline_load_open(SplineWalker *w) AT(0x1d70b0);

void spline_point(RwV3d *out, RwV3d *p0, RwV3d *p1, RwV3d *p2, RwV3d *p3, float t);     /* 0x1d88e8 */
void spline_tangent(RwV3d *out, RwV3d *p0, RwV3d *p1, RwV3d *p2, RwV3d *p3, float t);   /* 0x1d8a48 */
void catmull_rom_second_derivative(RwV3d *out, RwV3d *p0, RwV3d *p1, RwV3d *p2, RwV3d *p3, float t);  /* 0x1d8ba0 */
void spline_advance(SplineWalker *w, float step);
float spline_param_gap(SplineWalker *w, float p);            /* 0x1d72e8 */
float spline_param_midpoint(SplineWalker *w, float p);       /* 0x1d7338 */
void spline_newton_crossing(SplineWalker *w, float tolerance);  /* 0x1d7bd0 */
void spline_halley_nearest(SplineWalker *w, float tolerance);   /* 0x1d7e40 */
void spline_bisect_outside(SplineWalker *w, float param, float tolerance);  /* 0x1d80f0 */
float spline_polyline_nearest(SplineWalker *w);              /* 0x1d8688 */                                         /* 0x1d8e10 */

/* abs.s, as the game uses it. */
static __inline__ float fpu_abs(float x)
{
    float r;
    __asm__("abs.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

#endif
