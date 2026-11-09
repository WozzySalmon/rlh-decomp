/* water_grid_free 0x1e3fe8: byte for byte the original's (match_check.py: MATCH, 2026-11-09).
 * Frees the buffers of water grid slot N (1 to 64; others ignored) that is in use: the positions, each layer's texture coordinates and the layer array, the heights, the velocities and the accelerations, clearing each pointer, then marks the slot unused (verified: disassembly). The slot index is decremented inside the `if` and the array is indexed by it each time: that is what keeps the index in a0 for the test and copies it to s3 for the calls (verified). */
#include "water.h"
#include "save.h"

#define GRID (&water_grids[grid_index])

void water_grid_free(int grid_index)
{
    int i;

    if ((unsigned int)(grid_index - 1) < WATER_GRID_SLOTS) {
        grid_index--;
        if (GRID->used) {
            if (GRID->positions) {
                mem_free_tracked(GRID->positions);
                GRID->positions = 0;
            }
            if (GRID->layers) {
                for (i = 0; i < GRID->layer_count; i++) {
                    if (GRID->layers[i].uvs) {
                        mem_free_tracked(GRID->layers[i].uvs);
                        GRID->layers[i].uvs = 0;
                    }
                }
                if (GRID->layers) {
                    mem_free_tracked(GRID->layers);
                    GRID->layers = 0;
                }
            }
            if (GRID->heights) {
                mem_free_tracked(GRID->heights);
                GRID->heights = 0;
            }
            if (GRID->velocity) {
                mem_free_tracked(GRID->velocity);
                GRID->velocity = 0;
            }
            if (GRID->accel) {
                mem_free_tracked(GRID->accel);
                GRID->accel = 0;
            }
            GRID->used = 0;
        }
    }
}
