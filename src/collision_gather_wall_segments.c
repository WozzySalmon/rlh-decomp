/* collision_gather_wall_segments 0x1a3d28: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since
 * each switch case reads the mask itself (the original's four separate lw 0(s4) loads), the case bodies follow the
 * original's order (7, 5, 6, 0x13) with case 7's three tests as one && chain whose break keeps its last test
 * inverted to beq, and the two segment ends are copied field by field through element pointers (the original's
 * addiu v1,a1,2400 for b[i])).
 * Copies into `walls` each per-frame wall segment that this actor's kind collides with (kind 6 skips mask
 * 0x40000000, kind 5 0x20000000, kind 7 0x10000000 unless it is type 0x1c with model 0x5c while game_state is
 * 0x41, kind 0x13 the sign bit), whose height band overlaps y .. y + step and whose segment touches the circle of
 * radius `reach` round `at` (verified). */
#include "collision.h"
#include "actor_kind.h"
#include "screen.h"

void collision_gather_wall_segments(Actor *actor, RwV3d *at, WallList *walls, float step, float reach)
{
    XzPoint centre, a, b, *pa, *pb;
    float y = at->y, top = y + step;
    int i;

    centre.x = at->x;
    centre.z = at->z;
    for (i = 0; i < frame_walls.count; i++) {
        switch (actor->kind) {
        case KIND_CREATURE:
            if (frame_walls.kind[i] & 0x10000000) {
                if (actor->type == 0x1c && actor->model == 0x5c && game_state == 0x41)
                    break;
                continue;
            }
            break;
        case KIND_PLAYER:
            if (frame_walls.kind[i] & 0x20000000)
                continue;
            break;
        case KIND_NPC:
            if (frame_walls.kind[i] & 0x40000000)
                continue;
            break;
        case KIND_AMMO:
            if (frame_walls.kind[i] < 0)
                continue;
            break;
        }
        if (top < frame_walls.low[i])
            continue;
        if (frame_walls.high[i] < y)
            continue;
        pa = &frame_walls.a[i];
        pb = &frame_walls.b[i];
        a.x = pa->x;
        a.z = pa->z;
        b.x = pb->x;
        b.z = pb->z;
        if (collision_segment_in_circle(&a, &b, &centre, reach) == 1)
            wall_list_add(walls, &a, &b);
    }
}
