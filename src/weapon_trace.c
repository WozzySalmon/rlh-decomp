/* weapon_trace 0x145430: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the three vectors
 * are declared hit, ray_from, ray_to in the original's slot order and the two arms reuse them, start is unsigned
 * (so -1 is lui/ori), each arm's found path is the fall-through with a plain return after it, and each class tail
 * is an if chain (word == 2, then word == 0, else 2)).
 * A shot's line from `from` to `to`. First the
 * nearest actor on it (actor_segment_query, `shooter` skipped; mode
 * 0x38 | flag, plus 2 when flag2); its hit point goes to *actor_point.
 * Then the world between `from` and that point (or `to` when no actor
 * was hit), the world hit's normal also going to *actor_point and its
 * point to *point. A world hit closer than the actor clears *actor_hit
 * and copies the actor's hit point to *to. Returns 0 nothing hit, 1 an
 * actor with a clear line, else by the surface's word: 3 when it is 2,
 * 2 otherwise, and 0 (after an actor) or 4 (no actor) when it is 0.
 * Verified from the disassembly; the roles are inferred. */
#include "weapon.h"
#include "collision.h"
#include "camera_actor.h"


int weapon_trace(Actor *shooter, RwV3d *from, RwV3d *to, int *actor_hit, RwV3d *actor_point, RwV3d *point, int flag, int flag2)
{
    /* Three vectors, the order of their declaration the original's stack
     * slots (+0, +16, +32): the actor arm traces ray_from -> ray_to and
     * keeps the actor's hit point in hit, read back after the call; the
     * world arm reuses hit and ray_from for its from -> to. */
    RwV3d hit, ray_from, ray_to;
    int surface = 0;
    unsigned int start;
    int found;
    int word;
    unsigned int mode;

    flag = flag != 0;
    mode = flag2 ? (flag | 0x3a) : (flag | 0x38);
    *actor_hit = (int)actor_segment_query(shooter, from, to, actor_point, mode, 9.999999933815813e+36f);
    start = shooter ? actor_target_index(shooter) : -1;
    if (*actor_hit) {
        ray_from.x = from->x; ray_from.y = from->y; ray_from.z = from->z;
        hit.x = actor_point->x; hit.y = actor_point->y; hit.z = actor_point->z;
        ray_to.x = actor_point->x; ray_to.y = actor_point->y; ray_to.z = actor_point->z;
        found = collision_trace_ray_surface(&ray_from, &ray_to, actor_point, point, 0, &surface, 0, start);
        if (found) {
            *actor_hit = 0;
            to->x = hit.x; to->y = hit.y; to->z = hit.z;
            word = hit_surface_word((int *)surface);
            if (word == 2)
                return 3;
            if (word == 0)
                return 0;
            return 2;
        }
        return 1;
    } else {
        hit.x = from->x; hit.y = from->y; hit.z = from->z;
        ray_from.x = to->x; ray_from.y = to->y; ray_from.z = to->z;
        found = collision_trace_ray_surface(&hit, &ray_from, actor_point, point, 0, &surface, 0, start);
        if (found) {
            word = hit_surface_word((int *)surface);
            if (word == 2)
                return 3;
            if (word == 0)
                return 4;
            return 2;
        }
        return 0;
    }
}
