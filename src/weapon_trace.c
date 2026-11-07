/* weapon_trace 0x145430: a shot's line from `from` to `to`. First the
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
#include "camera_actor.h"

int hit_surface_word(int *object);   /* 0x1d33e8 */
int actor_target_index(Actor *actor);   /* 0x18c428 */
int collision_trace_ray_surface(RwV3d *from, RwV3d *to, RwV3d *out_normal, RwV3d *out_point,
                                float *out_t, int *out_surface, int world_only, int start);

int weapon_trace(Actor *shooter, RwV3d *from, RwV3d *to, int *actor_hit, RwV3d *actor_point, RwV3d *point, int flag, int flag2)
{
    int surface = 0;
    int start;
    int found;
    int word;
    unsigned int mode;

    flag = flag != 0;
    mode = flag2 ? (flag | 0x3a) : (flag | 0x38);
    *actor_hit = (int)actor_segment_query((int)shooter, from, to, actor_point, mode, 9.999999933815813e+36f);
    start = shooter ? actor_target_index(shooter) : -1;
    if (*actor_hit) {
        RwV3d a, b, hit;

        a.x = from->x; a.y = from->y; a.z = from->z;
        b.x = actor_point->x; b.y = actor_point->y; b.z = actor_point->z;
        hit.x = actor_point->x; hit.y = actor_point->y; hit.z = actor_point->z;
        found = collision_trace_ray_surface(&a, &b, actor_point, point, 0, &surface, 0, start);
        if (!found)
            return 1;
        *actor_hit = 0;
        to->x = hit.x; to->y = hit.y; to->z = hit.z;
        word = hit_surface_word((int *)surface);
        if (word == 2)
            return 3;
        return word ? 2 : 0;
    } else {
        RwV3d a, b;

        a.x = from->x; a.y = from->y; a.z = from->z;
        b.x = to->x; b.y = to->y; b.z = to->z;
        found = collision_trace_ray_surface(&a, &b, actor_point, point, 0, &surface, 0, start);
        if (!found)
            return 0;
        word = hit_surface_word((int *)surface);
        if (word == 2)
            return 3;
        return word ? 2 : 4;
    }
}
