/* automap_build_rooms 0x1660e8: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * For each loaded floor: frees its old rooms and parts buffers, counts the geometry's meshes (automap_mesh_count),
 * allocates the parts (4 bytes per mesh) and rooms (8 bytes per material) buffers, then makes a room for every
 * material whose name ends in "_floor" (warns about unlabelled ones): a room for a name seen before copies that
 * room's part range; a new one collects its rim parts with automap_room_mesh_match and warns when it finds none.
 * The rooms buffer is shrunk to the rooms made at the end (verified: disassembly; the port's note). */
#include "automap.h"
#include "model.h"
#include "system.h"

/* The geometry's material count, in the part of AutomapGeometry that automap.h leaves open (+0x24; verified). */
typedef struct AutomapGeometryMaterials {
    char unknown_00[0x24];       /* open */
    int material_count;          /* +0x24 (verified) */
} AutomapGeometryMaterials;

/* The floor's part count: AutomapRoomBuild's last field, in the 2 bytes AutomapFloor leaves open at +0x1d6 (verified). */
#define PART_COUNT (((AutomapRoomBuild *)&floor->rooms)->part_count)

void automap_build_rooms(void)
{
    int i;
    int j;
    int k;
    int mesh_count;
    int material_count;

    for (i = 0; i < automap_floor_table.floor_count; i++) {
        AutomapFloor *floor = &automap_floor_table.floors[i];
        AutomapGeometry *geometry = floor->geometry;

        if (geometry == 0) {
            debug_printf("Warning: no material table generated for map %d\n", i);
            continue;
        }
        material_count = ((AutomapGeometryMaterials *)geometry)->material_count;
        if (floor->rooms) {
            mem_free_tracked(floor->rooms);
            floor->rooms = 0;
        }
        if (floor->parts) {
            mem_free_tracked(floor->parts);
            floor->parts = 0;
        }
        mesh_count = 0;
        RpGeometryForAllMeshes(geometry, automap_mesh_count, &mesh_count);
        if (floor->parts) {
            mem_free_tracked(floor->parts);
            floor->parts = 0;
        }
        if (floor->rooms) {
            mem_free_tracked(floor->rooms);
            floor->rooms = 0;
        }
        PART_COUNT = 0;
        floor->room_count = 0;
        floor->parts = mem_alloc_tracked(mesh_count * 4);
        floor->rooms = mem_alloc_tracked(material_count * 8);
        for (j = 0; j < material_count; j++) {
            void *material = floor->geometry->materials[j];
            char *name = model_name_get(material);
            AutomapRoom *room;
            int found;

            if (name == 0) {
                debug_printf("Warning: unlabelled material in automap (%d).\n", j);
                continue;
            }
            if (strcasecmp(strrchr(name, '_') + 1, "floor") != 0)
                continue;
            found = 0;
            room = &floor->rooms[floor->room_count];
            room->first_part = 0;
            room->end_part = 0;
            room->id = (int)material;
            floor->room_count++;
            for (k = 0; k < floor->room_count - 1; k++) {
                AutomapRoom *other = &floor->rooms[k];

                if (strcasecmp(name, model_name_get((void *)other->id)) == 0) {
                    found = 1;
                    room->id = (int)material;
                    room->first_part = other->first_part;
                    room->end_part = other->end_part;
                    floor->room_count++;
                    break;
                }
            }
            if (!found) {
                room->first_part = PART_COUNT;
                RpGeometryForAllMeshes(floor->geometry, automap_room_mesh_match, &floor->rooms);
                room->end_part = PART_COUNT;
                if (room->first_part == room->end_part)
                    debug_printf("Warning: floor material %s with no matching rim materials in map %d\n", name, i);
            }
        }
        floor->rooms = mem_realloc_tracked(floor->rooms, floor->room_count * 8);
    }
}
