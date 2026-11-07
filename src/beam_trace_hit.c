/* beam_trace_hit 0x12a048: traces a beam from `from` to `to`. If an actor is met first (actor_segment_query, limit 2, mode 26; stored in *hit_actor, the hit point in hit_point) it checks for a wall between `from` and that point: none gives 1, a wall clears *hit_actor and is classed below. With no actor it traces the world; no wall gives 0. The wall's surface class: type 2 gives 3, type 0 gives 4, any other 2. */
#include "gameplay.h"
#include "collision.h"
#include "camera_actor.h"

int beam_trace_hit(Actor *ignore, RwV3d *from, RwV3d *to, Actor **hit_actor, RwV3d *hit_point, RwV3d *hit_normal)
{
    RwV3d a, b;
    int surface = 0;
    int type;

    *hit_actor = actor_segment_query(2.0f, ignore, from, to, hit_point, 26);
    if (*hit_actor) {
        a = *from;
        b = *hit_point;
        if (!collision_trace_ray_surface(&a, &b, hit_point, hit_normal, 0, &surface, 0, -1))
            return 1;
        *hit_actor = 0;
    } else {
        a = *from;
        b = *to;
        if (!collision_trace_ray_surface(&a, &b, hit_point, hit_normal, 0, &surface, 0, -1))
            return 0;
    }
    type = hit_surface_word((int *)surface);
    if (type == 2)
        return 3;
    return type ? 2 : 4;
}
