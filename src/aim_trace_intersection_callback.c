/* aim_trace_intersection_callback 0x1a0740: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * The callback of aim_trace_world_line's world intersection (verified: disassembly): unless the atomic belongs to the
 * clump the trace ignores (atomic +0x3c), tests the aim ray against it, keeping the nearer distance, and records
 * the atomic as the hit when the distance came down. Returns the atomic. */
#include "aim_trace.h"

void *aim_trace_intersection_callback(void *intersection, void *sector, void *atomic, AimTrace *trace)
{
    float before;

    if (*(void **)((char *)atomic + 0x3c) != trace->ignore) {
        before = trace->distance;
        RpAtomicForAllIntersections(atomic, trace, aim_trace_distance_cb, &trace->distance);
        if (trace->distance < before)
            trace->hit = atomic;
    }
    return atomic;
}
