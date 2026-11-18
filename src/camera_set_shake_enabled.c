/* camera_set_shake_enabled 0x1a0718: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Stores the camera's shake-enabled flag. */
#include "camera.h"

void camera_set_shake_enabled(Camera *camera, int flag)
{
    camera->shake_enabled = flag;
}

/* aim_trace_distance_cb 0x1a0720 (no export entry: in camera_set_shake_enabled's range): an intersection
 * callback that keeps the smaller distance in *nearest; returns the item, so the walk goes on (verified from the
 * words). */
void *aim_trace_distance_cb(void *intersection, void *item, float distance, float *nearest)
{
    if (distance < *nearest)
        *nearest = distance;
    return item;
}
