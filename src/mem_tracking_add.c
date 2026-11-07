/* mem_tracking_add 0x1bb570: records an allocation in the tracking table and updates the per-layer used, peak and high-water statistics. */
#include "mem.h"

static unsigned int max_u(unsigned int a, unsigned int b)
{
    return a < b ? b : a;
}

void mem_tracking_add(unsigned int pointer, unsigned int size, int layer)
{
    MemTrackRec *rec = mem_tracking_find(pointer, 0);
    unsigned int count = mem_state.count + 1;
    unsigned int layer_size;
    unsigned int end;
    unsigned int offset;
    int low = layer < 7;
    int i;

    mem_state.count = count;
    if (mem_state.count_peak < count)
        mem_state.count_peak = count;
    rec->size = size;
    layer_size = heap_state[layer];
    rec->layer = layer;
    mem_state.used[layer] += size;
    rec->pointer = pointer;
    mem_state.total_used += size;

    end = pointer + size;
    if (layer_size == 0 && low) {
        /* no peaks for the small unsized layers */
    } else {
        if (((unsigned int *)pointer)[-1] == pointer) {
            offset = end - (unsigned int)mem_state.heaps[layer];
            if (mem_state.peak[layer] < offset && layer_size != 0)
                mem_state.peak[layer] = offset;
        } else {
            if (mem_state.peak[layer] < layer_size)
                mem_state.peak[layer] = layer_size + 1;
        }
        if (mem_state.peak[layer] < mem_state.used[layer])
            mem_state.peak[layer] = mem_state.used[layer];
    }
    if (!low) {
        end = (unsigned int)mem_state.heaps[7];
        for (i = 0; i < 6; i++)
            end += max_u(heap_state[7 + i], mem_state.peak[7 + i]);
    }
    if (mem_state.high_water < end && layer != 6) {
        mem_state.high_water = end;
        mem_high_water_layer = layer;
        if (heap_state[layer] == 0 && heap_state[7] != 0)
            mem_state.peak[layer] = 1;
    }
}
