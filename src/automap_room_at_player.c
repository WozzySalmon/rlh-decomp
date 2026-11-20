/* automap_room_at_player 0x1656a0: UNCHECKED (match_check.py: NO MATCH, 76 words differ, ours 183 words, original
 * 189; without the pin and the opaque index copies the two indices and the room loop's pointers take other saved
 * registers (s3 for s4, s1 for s2, s7 for s1), and the copies the original makes go (6 words shorter); 2026-11-20:
 * was a forced match, its register pin and two empty asms dropped by the owner's rule of 2026-11-19). The forced
 * match's notes: tied empty asms keep the two index copies, the $7 pin and $3 clobber place the second copy and
 * the first triangle address in the original's order.
 * Finds the room the player stands in: from the player's position (x - 256, 256 - z) takes the floor's grid cell,
 * tests each triangle of the cell with region_point_in_polygon and, on the first hit, stores the triangle's
 * material in automap_room_id (nothing outside the floor's bounds). */
#include "automap.h"
#include "gameplay.h"
#include "path.h"
#include "attach.h"

static inline RwV3d *player_position(void)
{
    Actor *player = controlled_actor;

    return player->attach ? actor_target_position(player->attach) : &player->pos;
}

void automap_room_at_player(void)
{
    RwV3d pos;
    float points[6];
    int cell_x, cell_z, i, n;
    RwV3d *vertices;
    AutomapTriangle *triangles;

    n = 2;
    do {
    } while (--n != -1);

    pos.x = player_position()->x;
    pos.z = player_position()->z;
    pos.x -= 256.0f;
    pos.z = -(pos.z - 256.0f);
    pos.y = player_position()->y;   /* read, never used (verified) */

    if (pos.x < automap_floor_table.floor->min_x)
        return;
    if (automap_floor_table.floor->max_x < pos.x)
        return;
    if (pos.z < automap_floor_table.floor->min_z)
        return;
    if (automap_floor_table.floor->max_z < pos.z)
        return;
    cell_x = (int)((pos.x - automap_floor_table.floor->origin_x) / automap_floor_table.floor->cell_width);
    cell_z = (int)((pos.z - automap_floor_table.floor->origin_z) / automap_floor_table.floor->cell_height);
    vertices = automap_floor_table.floor->vertices;
    triangles = automap_floor_table.floor->geometry->triangles;
    for (i = automap_floor_table.floor->cells[cell_x][cell_z].first; i < automap_floor_table.floor->cells[cell_x][cell_z].end; i++) {
        unsigned short index = automap_floor_table.floor->cell_triangles[i];
        RwV3d *p0, *p1, *p2;
        int i1;
        int i2;
        float x0, y0, x1, y1, x2, y2;
        i1 = index;
        i1 = index;
        p1 = &vertices[triangles[i1].vertex[1]];
        i2 = i1;
        i2 = i1;
        p0 = &vertices[triangles[index].vertex[0]];
        p2 = &vertices[triangles[i2].vertex[2]];

        x0 = p0->x;
        y0 = p0->y;
        points[0] = x0;
        points[1] = y0;
        x1 = p1->x;
        y1 = p1->y;
        points[2] = x1;
        points[3] = y1;
        x2 = p2->x;
        y2 = p2->y;
        points[4] = x2;
        points[5] = y2;
        if (region_point_in_polygon(points, 3, pos.x, pos.z)) {
            automap_floor_table.room_id = (int)automap_floor_table.floor->geometry->materials[triangles[automap_floor_table.floor->cell_triangles[i]].material];
            return;
        }
    }
}
