/* automap_room_mesh_match 0x164ed8: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * A RpGeometryForAllMeshes callback of automap_build_rooms: takes the name of the last room's material, replaces
 * what follows its last '_' with "rim", and when that matches the mesh's material name from the sixth character on
 * (case-insensitive) appends the mesh to the floor's parts; returns the mesh (verified: disassembly; the port's
 * note). */
#include "automap.h"
#include "model.h"
#include "system.h"

AutomapPart *automap_room_mesh_match(AutomapPart *mesh, int unused, AutomapRoomBuild *build)
{
    char name[256];
    char *room_name = model_name_get((void *)build->rooms[build->room_count - 1].id);
    char *mesh_name = model_name_get(mesh->material);
    char *underscore;

    strcpy(name, room_name);
    underscore = strrchr(name, '_');
    underscore[1] = 'r';
    underscore[2] = 'i';
    underscore[3] = 'm';
    underscore[4] = 0;
    if (strcasecmp(name + 5, mesh_name + 5) != 0)
        return mesh;
    build->parts[build->part_count] = mesh;
    build->part_count++;
    return mesh;
}
