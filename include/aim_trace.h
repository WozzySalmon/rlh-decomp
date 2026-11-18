/* aim_trace.h: the aim ray the weapon code casts through the view (batch 59). */
#ifndef AIM_TRACE_H
#define AIM_TRACE_H
#include "rlh.h"
#include "actor.h"
#include "collision.h"

/* The record aim_trace_world_line builds on its stack and hands to RenderWare as both the intersection and the
 * callback's data (verified: disassembly). */
typedef struct AimTrace {
    LineIntersection line;       /* +0x00 the ray: near and far points of the screen position, type 1 (verified) */
    void *hit;                   /* +0x1c the atomic hit that came nearest so far; 0 none (verified) */
    float distance;              /* +0x20 its distance along the ray as a fraction, starting at aim_trace_infinity (verified) */
    void *ignore;                /* +0x24 an object (a clump) whose atomics the ray skips (verified) */
} AimTrace;

extern float aim_trace_infinity AT_ABS(0x410250);   /* the distance a trace starts from; the ELF holds FLT_MAX (verified: loaded into AimTrace.distance) */

void *camera_screen_pos_to_near_far_points(void *camera, RwV3d *points, float *screen_pos);   /* 0x1f2548: returns the camera (verified: v0 = s2 = a0); the ray under a screen position: near point to points[0], far point to points[1] (inferred from aim_trace_world_line) */
void *RpAtomicForAllIntersections(void *atomic, void *intersection, void *callback, void *data);   /* 0x26fe78 (arguments verified from aim_trace_intersection_callback; result unused) */
void *RpWorldForAllAtomicIntersections(void *world, void *intersection, void *callback, void *data);   /* 0x2727c8 (arguments verified from aim_trace_world_line; result unused) */
void *aim_trace_distance_cb(void *intersection, void *item, float distance, float *nearest) AT_FN(0x1a0720);   /* unnamed: keeps the smaller distance in *nearest (if distance < *nearest, *nearest = distance), returns item (verified); RpAtomicForAllIntersections' callback */
void *aim_trace_intersection_callback(void *intersection, void *sector, void *atomic, AimTrace *trace);   /* 0x1a0740: RpWorldForAllAtomicIntersections' callback: tests the atomic unless it belongs to trace->ignore, and records it in trace->hit when it came nearer; returns the atomic (verified) */
void *aim_trace_world_line(void *camera, void *world, int x, int y, RwV3d *point_out, void *ignore);   /* 0x1a07b8: casts the ray under screen position (x, y) through the world; writes the hit point (or the far point on a miss) to *point_out; returns the atomic hit, 0 none (verified) */

#endif
