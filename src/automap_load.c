/* automap_load 0x166558: UNCHECKED (match_check.py: NO MATCH, 6 words differ, ours 90 words, original 90; the 1
 * and the floor table address swap registers (ours s2 and s1, the original s1 and s2); using the 1 for the reload
 * or restore flags, declaring it later or writing the tests other ways doesn't swap them back; 2026-11-20: was a
 * forced match, its empty asm dropped by the owner's rule of 2026-11-19). The forced match's notes: an empty asm
 * uses the 1 once more (nudge: s1 for the 1, s2 for the table address) and the two resets are separate locals
 * (reload, restore), so both zero stores stay.
 * Loads the automap when the level has a first floor model (interface group 522's
 * clump): for a new level, or loading a save in mode 1 or 2, sets the scale to 0.002, no floors, pan 0, loads the floors'
 * geometry, restores the saved state for game_state, saves the vertex colours and builds the grid and the rooms; for a save
 * loaded in mode 3 or 4 only restores the state. Then selects floor 0 (verified: disassembly; the port's note).
 * The forms the words show (verified): `fresh = one && clump` (an int `one`, not the literal 1, gives the original's
 * `daddu s0,s1,zero; movz s0,zero,v0`), the 1/2 and 3/4 tests as `||` assignments, the four zero stores written pan_x, pan_y,
 * floor_count, floor (the compiler emits the last one first), and floor before floor_index. */
#include "automap.h"
#include "anim.h"
#include "level.h"
#include "screen.h"

void automap_load(void)
{
    int one = 1;
    int fresh;
    int reload;
    int restore;

    if (model_records[522].clump) {
        mem_layer_push(3, 0);
        fresh = 0;
        if (save_get_load_mode() == 0)
            fresh = one && model_records[522].clump;
        if (!fresh) {
            reload = 0;
            if (save_get_load_mode() == one || save_get_load_mode() == 2)
                reload = 1;
            fresh = reload;
        }
        if (fresh) {
            automap_floor_table.scale = 0.002f;
            automap_floor_table.pan_x = 0;
            automap_floor_table.pan_y = 0;
            automap_floor_table.floor_count = 0;
            automap_floor_table.floor = 0;
            automap_load_floor_geometry();
            automap_state_restore(game_state);
            automap_save_vertex_colours();
            automap_build_grid();
            automap_build_rooms();
        } else {
            restore = 0;
            if (save_get_load_mode() == 3 || save_get_load_mode() == 4)
                restore = 1;
            if (restore)
                automap_state_restore(game_state);
        }
        automap_floor_table.floor = &automap_floor_table.floors[0];
        automap_floor_table.floor_index = 0;
        mem_layer_pop(3);
    }
}
