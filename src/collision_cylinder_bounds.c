/* collision_cylinder_bounds 0x1a7230: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 *
 * Debug draw: refreshes the body's bounds (body_update_bounds) and draws a cylinder at its position with its step (+0x34) and radius (+0x50) (verified: the words; the draw arguments' roles inferred). Tail-calls debug_draw_cylinder. */
#include "collision.h"
#include "system.h"

void collision_cylinder_bounds(Body *body)
{
    body_update_bounds(body);
    debug_draw_cylinder(&body->pos, body->step, body->radius);
}
