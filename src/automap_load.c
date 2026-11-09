/* automap_load 0x166558: UNCHECKED (match_check.py: NO MATCH, 72 words differ, ours 89 words, original 90; same shape, but the saved registers are swapped (the original keeps the constant 1 in s1 and the model table address in s2; ours the reverse) and the original makes `fresh` with `move s0,s1; movz s0,zero,v0` where ours has `movn s0,s2,v0`). Loads the automap when the level has a first floor model (interface group 522's clump): for a new level, or loading a save in mode 1 or 2, sets the scale to 0.002, no floors, pan 0, loads the floors' geometry, restores the saved state for game_state, saves the vertex colours and builds the grid and the rooms; for a save loaded in mode 3 or 4 only restores the state. Then selects floor 0 (verified: disassembly; the port's note). */
#include "automap.h"
#include "anim.h"
#include "level.h"
#include "screen.h"

void automap_load(void)
{
    int fresh;
    int one = 1;

    if (model_records[522].clump) {
        mem_layer_push(3, 0);
        fresh = 0;
        if (save_get_load_mode() == 0)
            fresh = model_records[522].clump == 0 ? 0 : one;
        if (!fresh) {
            if (save_get_load_mode() == one || save_get_load_mode() == 2)
                fresh = 1;
        }
        if (fresh) {
            automap_floor_table.scale = 0.002f;
            automap_floor_table.floor = 0;
            automap_floor_table.pan_x = 0;
            automap_floor_table.pan_y = 0;
            automap_floor_table.floor_count = 0;
            automap_load_floor_geometry();
            automap_state_restore(game_state);
            automap_save_vertex_colours();
            automap_build_grid();
            automap_build_rooms();
        } else {
            fresh = 0;
            if (save_get_load_mode() == 3 || save_get_load_mode() == 4)
                fresh = 1;
            if (fresh)
                automap_state_restore(game_state);
        }
        automap_floor_table.floor_index = 0;
        automap_floor_table.floor = &automap_floor_table.floors[0];
        mem_layer_pop(3);
    }
}
