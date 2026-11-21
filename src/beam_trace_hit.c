/* beam_trace_hit 0x12a048: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the three
 * vectors are copied component by component and the no-hit return is a goto to a label after the surface class).
 * Traces a beam from `from` to `to`. If an actor is met first (actor_segment_query, limit 2, mode 26; stored in
 * *hit_actor, the hit point in hit_point) it checks for a wall between `from` and that point: none gives 1, a wall
 * clears *hit_actor and is classed below. With no actor it traces the world; no wall gives 0. The wall's surface
 * class: type 2 gives 3, type 0 gives 4, any other 2.
 * The vectors are three locals copied component by component (`lwc1`/`swc1`), the hit point's twice: the first
 * copy's words are never read (verified in the words), and the two arms use different ones (the actor arm traces
 * a -> c, the world arm b -> a).
 * The no-hit `goto` stays: the original branches straight to the epilogue with `daddu v0,zero,zero` in its
 * annulled delay slot, which needs the one-instruction block after the class; a plain `return 0;` there gives
 * `bne`/`nop`/`beq`/`move` and 89 words against the original's 87 (checked 2026-11-16). */
#include "gameplay.h"
#include "collision.h"
#include "camera_actor.h"

int beam_trace_hit(Actor *ignore, RwV3d *from, RwV3d *to, Actor **hit_actor, RwV3d *hit_point, RwV3d *hit_normal)
{
    RwV3d b, a, c;
    int surface = 0;
    int type;

    *hit_actor = actor_segment_query(ignore, from, to, hit_point, 26, 2.0f);
    if (*hit_actor) {
        a.x = from->x;
        a.y = from->y;
        a.z = from->z;
        b.x = hit_point->x;
        b.y = hit_point->y;
        b.z = hit_point->z;
        c.x = hit_point->x;
        c.y = hit_point->y;
        c.z = hit_point->z;
        if (collision_trace_ray_surface(&a, &c, hit_point, hit_normal, 0, &surface, 0, -1)) {
            *hit_actor = 0;
        } else {
            return 1;
        }
    } else {
        b.x = from->x;
        b.y = from->y;
        b.z = from->z;
        a.x = to->x;
        a.y = to->y;
        a.z = to->z;
        if (!collision_trace_ray_surface(&b, &a, hit_point, hit_normal, 0, &surface, 0, -1))
            goto nohit;
    }
    type = hit_surface_word((int *)surface);
    if (type == 2)
        return 3;
    return type ? 2 : 4;
nohit:
    return 0;
}
