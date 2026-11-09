/* aim_trace_find_actor 0x1a0918: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Traces the aim line under screen position (x, y) through the base world and finds the actor owning what it hit
 * (verified: disassembly). */
#include "weapon.h"
#include "aim_trace.h"
#include "camera.h"
#include "save.h"
#include "world.h"
#include "gameplay.h"

OWN(0x410244, void *game_view);

int aim_trace_find_actor(void *camera, int x, int y, Actor **actor_out, RwV3d *point, int ignore_controlled)
{
    void *ignore = 0;
    void *view = game_view;
    void *world = world_sections[WORLD_BASE].world;
    void *hit;
    void *clump;
    Actor *holder;
    int i;

    *actor_out = 0;
    if (ignore_controlled) {
        holder = controlled_actor;
        if (holder) {
            if (holder->anim)
                ignore = holder->anim->clump;
        }
    }
    hit = aim_trace_world_line(view, world, x, y, point, ignore);
    if (!hit)
        return 0;
    clump = *(void **)((char *)hit + 0x3c);
    for (i = 0; i < *actor_list_count && !*actor_out; i++) {
        Actor *actor = actor_list_at(&actor_list_pool, i);

        if (actor->anim && actor->anim->clump == clump)
            *actor_out = actor;
    }
    return *actor_out != 0;
}
