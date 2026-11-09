/* aim_trace_world_line 0x1a07b8: byte for byte the original's (match_check.py: MATCH, 2026-11-09).
 * Casts the ray under screen position (x, y) through the world (verified: disassembly): the screen position goes to
 * camera_screen_pos_to_near_far_points for the ray's two points, then every atomic the ray passes is offered to
 * aim_trace_intersection_callback, which keeps the nearest (its distance is a fraction of the ray). On a hit the hit
 * point is start + distance x (end - start), else the end point; written to *point_out. Returns the atomic hit or 0.
 * The original builds the points in 16-byte stack vectors (start, end, difference, scaled, sum), so does the C.
 * camera_screen_pos_to_near_far_points returns a value in v0 (verified: its disassembly ends with daddu v0,s2,zero;
 * aim_trace.h says so since 2026-11-09), and the original's v0 being busy after the call is what puts the address
 * of aim_trace_infinity in v1 rather than v0 (verified: the match). */
#include "aim_trace.h"

typedef struct AimVec { float x, y, z, w; } AimVec;   /* the original's vector temporaries take 16 bytes of stack each (verified: frame layout) */

void *aim_trace_world_line(void *camera, void *world, int x, int y, RwV3d *point_out, void *ignore)
{
    float screen[2];
    AimTrace trace;
    AimVec a, b, p, s, d;

    screen[0] = (float)x;
    screen[1] = (float)y;
    trace.line.type = 1;
    camera_screen_pos_to_near_far_points(camera, &trace.line.start, screen);
    trace.distance = aim_trace_infinity;
    trace.ignore = ignore;
    trace.hit = 0;
    RpWorldForAllAtomicIntersections(world, &trace, aim_trace_intersection_callback, &trace);
    if (trace.hit) {
        a.x = trace.line.start.x;
        a.y = trace.line.start.y;
        a.z = trace.line.start.z;
        b.x = trace.line.end.x;
        b.y = trace.line.end.y;
        b.z = trace.line.end.z;
        d.x = b.x - a.x;
        d.y = b.y - a.y;
        d.z = b.z - a.z;
        s.x = trace.distance * d.x;
        s.y = trace.distance * d.y;
        s.z = trace.distance * d.z;
        p.x = a.x + s.x;
        p.y = a.y + s.y;
        p.z = a.z + s.z;
        point_out->x = p.x;
        point_out->y = p.y;
        point_out->z = p.z;
    } else {
        a.x = trace.line.end.x;
        a.y = trace.line.end.y;
        a.z = trace.line.end.z;
        point_out->x = a.x;
        point_out->y = a.y;
        point_out->z = a.z;
    }
    return trace.hit;
}
