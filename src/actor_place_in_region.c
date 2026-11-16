/* actor_place_in_region 0x193478: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ; its
 * normal-build link is BROKEN only because actor.h declares this function with AT(0x193478), which puts a
 * definition in .data: see results/08.md).
 * Moves the actor to a point with the given height: for a region index below 512, the average of the region's
 * (x, z) points (the original divides even when the region has no points); otherwise the actor's own x and z (its
 * attachment's position when it has one). The move is actor_set_position with the attachment's matrix, else the
 * actor's own (verified from the disassembly; role inferred). */
#include "path.h"
#include "script_actions.h"

void actor_place_in_region(Actor *actor, int region, float height)
{
    RwV3d centre;
    Region *r;
    unsigned int i;
    RwV3d *position;
    RwMatrix *matrix;

    centre.x = 0;
    centre.y = 0;
    centre.z = 0;
    if ((unsigned int)region < 512) {
        r = &region_table[region];
        for (i = 0; i < r->point_count; i++) {
            centre.x += r->points[i * 2];
            centre.z += r->points[i * 2 + 1];
        }
        centre.x = centre.x / (float)(unsigned int)r->point_count;
        centre.z = centre.z / (float)(unsigned int)r->point_count;
    } else {
        position = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
        centre.x = position->x;
        centre.y = position->y;
        centre.z = position->z;
    }
    centre.y = height;
    matrix = actor->attach ? path_point_position(actor->attach) : (RwMatrix *)&actor->right;
    actor_set_position(actor, &centre, matrix);
}
