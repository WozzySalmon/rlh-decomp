/* automap_free_room_buffers 0x1663f0: UNCHECKED (match_check.py: NO MATCH, 14 words differ, ours 90 words, original 90; only the loop pointer: the original steps a pointer that starts 464 bytes into the floor table (fields at -48..0 from it), ours one that starts at the floor (fields at +416..+464); no source form tried moved it). When the automap is loaded: if a save is being loaded in mode 3 or 4 only automap_restore_vertex_colours runs (tail call); otherwise, inside memory layer 3, frees each floor's original vertex colours (+0x1c4), triangle list (+0x1a0), rooms (+0x1cc) and parts (+0x1d0) buffers, clears its object and geometry pointers, then drops the automap state, clears automap_loaded and zeroes the whole floor table (verified: disassembly). */
#include "automap.h"
#include "level.h"

OWN(0x40fbb0, int automap_loaded);

void automap_free_room_buffers(void)
{
    int loading;
    int i;
    AutomapFloor *floor;

    if (automap_loaded) {
        loading = 0;
        if (save_get_load_mode() == 3 || save_get_load_mode() == 4)
            loading = 1;
        if (loading) {
            automap_restore_vertex_colours();
        } else {
            mem_layer_push(3, 0);
            for (i = 0; i < automap_floor_table.floor_count; i++) {
                floor = &automap_floor_table.floors[i];
                if (*(void **)floor->unknown_1c4) {
                    mem_free_tracked(*(void **)floor->unknown_1c4);
                    *(void **)floor->unknown_1c4 = 0;
                }
                if (floor->cell_triangles) {
                    mem_free_tracked(floor->cell_triangles);
                    floor->cell_triangles = 0;
                }
                if (floor->rooms) {
                    mem_free_tracked(floor->rooms);
                    floor->rooms = 0;
                }
                if (floor->parts) {
                    mem_free_tracked(floor->parts);
                    floor->parts = 0;
                }
                floor->object = 0;
                floor->geometry = 0;
            }
            automap_floor_table.floor = 0;
            automap_state_drop();
            automap_loaded = 0;
            memset(&automap_floor_table, 0, 5268);
            mem_layer_pop(3);
        }
    }
}
