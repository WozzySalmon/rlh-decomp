/* collision_update 0x1a7960: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the post-callback
 * test is written as the original's bit-0 flip, `(flags ^ 1) & 1` (the other two tests stay `!(flags & N)`), which
 * gives xori+andi+beq instead of andi+bne).
 * One collision pass over all bodies: reset the wall segments, pre callbacks, body contacts, post callbacks,
 * contact callbacks, then the world sweep; the debug flags at 0x4102c8 skip the contacts (bit 1), post (bit 0) and
 * contact callbacks (bit 2) (verified). */
#include "collision.h"

void collision_update(void)
{
    collision_frame_reset();
    bodies_run_pre_cb();
    if (!(collision_debug_flags & 2))
        bodies_resolve_contacts();
    if ((collision_debug_flags ^ 1) & 1)
        bodies_run_post_cb();
    if (!(collision_debug_flags & 4))
        bodies_run_contact_cb();
    bodies_sweep_all();
}

/* line_clear_hit_cb 0x1a79e0 (no export entry: the export folds it into collision_update's range, so it is
 * written here, right after it, and compared as part of it). The line-test callback collision_line_clear passes:
 * any hit sets line_hit_seen and stops the walk (returns 0). Given a record, it first copies the triangle's normal
 * and point and the distance into it; the one caller passes none (verified from the words). */
void *line_clear_hit_cb(void *intersection, void *sector, void *triangle, float distance, LineClearHit *data)
{
    WorldTriangle *tri = triangle;

    if (data) {
        RwV3d *from = &tri->point;
        RwV3d *to = &data->point;

        data->normal.x = tri->normal.x;
        data->normal.y = tri->normal.y;
        data->normal.z = tri->normal.z;
        to->x = from->x;
        to->y = from->y;
        to->z = from->z;
        data->distance = distance;
    }
    line_hit_seen = 1;
    return 0;
}
