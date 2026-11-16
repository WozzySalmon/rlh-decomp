/* automap_free_room_buffers 0x1663f0: byte for byte the original's (match_check.py: MATCH, 2026-11-10, since the
 * change decomp-permuter found (its comment in the code)).
 * When the automap is loaded: if a save is being loaded in mode 3 or 4 only automap_restore_vertex_colours runs
 * (tail call); otherwise, inside memory layer 3, frees each floor's original vertex colours (+0x1c4), triangle list
 * (+0x1a0), rooms (+0x1cc) and parts (+0x1d0) buffers, clears its object (+0x1b8) and geometry (+0x1bc) pointers,
 * then drops the automap state, clears automap_loaded and zeroes the whole floor table (verified: disassembly).
 *
 * The original walks the table with a cursor that starts at the first floor's parts field (+0x1d0) and steps 476
 * bytes, so the other fields it frees are at negative offsets from it; the offsets are AutomapFloor's (automap.h). */
#include "automap.h"
#include "level.h"

OWN(0x40fbb0, int automap_loaded);

void automap_free_room_buffers(void)
{
    /* The locals below `cursor`, `four` and `rooms_at` add nothing to what the function does: each is a copy of a
     * value already at hand. Together they make the compiler keep the table's address in the register the
     * original's loop pointer is built from (s2; without them it is v1, one word's difference). Found by
     * decomp-permuter and cut down to these by research/permuter/minimise.py (2026-11-10); none can go. */
    int loading;
    int four;
    int i;
    char *rooms_at;
    AutomapFloorTable *table;
    char *cursor;
    int mode_again;
    void *colours;
    char *colours_at;
    int mode;

    if (automap_loaded) {
        mode = save_get_load_mode();
        loading = 0;
        mode_again = mode;
        if (mode_again == 3 || save_get_load_mode() == 4)
            loading = 1;
        if (loading) {
            automap_restore_vertex_colours();
        } else {
            mem_layer_push(3, 0);
            i = 0;
            table = &automap_floor_table;
            if (automap_floor_table.floor_count > 0) {
                cursor = (char *)&table->floors[0].parts;
                do {
                    rooms_at = cursor;
                    colours_at = cursor - 12;
                    colours = *(void **)colours_at;
                    if (colours) {                              /* +0x1c4 the original vertex colours */
                        mem_free_tracked(*(void **)colours_at);
                        *(void **)(cursor + -12) = 0;
                    }
                    if (*(void **)(cursor - 48)) {              /* +0x1a0 the triangle list */
                        mem_free_tracked(*(void **)(cursor - 48));
                        *(void **)(cursor - 48) = 0;
                    }
                    if (*(void **)(rooms_at - 4)) {             /* +0x1cc the rooms */
                        mem_free_tracked(*(void **)(rooms_at + -4));
                        four = 4;
                        *(void **)(rooms_at - four) = 0;
                    }
                    if (*(void **)cursor) {                     /* +0x1d0 the parts */
                        mem_free_tracked(*(void **)cursor);
                        *(void **)cursor = 0;
                    }
                    *(void **)(cursor - 24) = 0;                /* +0x1b8 the object */
                    *(void **)(cursor - 20) = 0;                /* +0x1bc the geometry */
                    cursor += 476;
                    i++;
                } while (i < automap_floor_table.floor_count);
            }
            automap_floor_table.floor = 0;
            automap_state_drop();
            automap_loaded = 0;
            memset(&automap_floor_table, 0, 5268);
            mem_layer_pop(3);
        }
    }
}
