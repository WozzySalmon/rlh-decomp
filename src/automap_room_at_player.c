/* automap_room_at_player 0x1656a0: finds the room the player stands in: from the player's position (x - 256, 256 -
 * z) takes the floor's grid cell, tests each triangle of the cell with region_point_in_polygon and, on the first
 * hit, stores the triangle's material in automap_room_id (nothing outside the floor's bounds). */
#include "automap.h"
#include "gameplay.h"
#include "path.h"
#include "attach.h"

static RwV3d *player_position(void)
{
    Actor *player = controlled_actor;

    return player->attach ? actor_target_position(player->attach) : &player->pos;
}

void automap_room_at_player(void)
{
    float x, y, z;
    float points[6];
    AutomapFloor *floor;
    int cell_x, cell_z, i;

    x = player_position()->x - 256.0f;
    z = -(player_position()->z - 256.0f);
    y = player_position()->y;   /* unused, but read (verified) */
    (void)y;
    floor = automap_floor;
    if (x < floor->min_x)
        return;
    if (floor->max_x < x)
        return;
    if (z < floor->min_z)
        return;
    if (floor->max_z < z)
        return;
    cell_x = (int)((x - floor->origin_x) / floor->cell_width);
    cell_z = (int)((z - floor->origin_z) / floor->cell_height);
    for (i = floor->cells[cell_x][cell_z].first; i < floor->cells[cell_x][cell_z].end; i++) {
        AutomapTriangle *tri = &floor->geometry->triangles[floor->cell_triangles[i]];

        points[0] = floor->vertices[tri->vertex[0]].x;
        points[1] = floor->vertices[tri->vertex[0]].y;
        points[2] = floor->vertices[tri->vertex[1]].x;
        points[3] = floor->vertices[tri->vertex[1]].y;
        points[4] = floor->vertices[tri->vertex[2]].x;
        points[5] = floor->vertices[tri->vertex[2]].y;
        if (region_point_in_polygon(points, 3, x, z)) {
            automap_room_id = (int)floor->geometry->materials[tri->material];
            return;
        }
    }
}
