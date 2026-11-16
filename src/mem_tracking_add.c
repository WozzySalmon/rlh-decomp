/* mem_tracking_add 0x1bb570: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since a named temp
 * for the used count keeps the layer store before the used store, with register nudges for the layer size and the
 * next peak).
 * records an allocation in the tracking table and updates the per-layer used, peak and high-water statistics. */
#include "mem.h"

OWN(0x4104d4, int mem_high_water_layer);   /* mem.h names it */

static inline unsigned int max_u(unsigned int a, unsigned int b)
{
    return a < b ? b : a;
}

void mem_tracking_add(unsigned int pointer, unsigned int size, int layer)
{
    MemTrackRec *rec = mem_tracking_find(pointer, 0);
    unsigned int count = mem_state.count + 1;
    register unsigned int layer_size asm("$6");   /* nudge: the original keeps the layer size in a2 */
    unsigned int end;
    unsigned int offset;
    unsigned int high;
    unsigned int used_amt;
    register unsigned int next asm("$2");   /* nudge: the original keeps the new peak in v0 */
    int i;

    mem_state.count = count;
    if (mem_state.count_peak < count)
        mem_state.count_peak = count;
    rec->size = size;
    used_amt = mem_state.used[layer];
    layer_size = heap_state[layer];
    rec->layer = layer;
    mem_state.used[layer] = used_amt + size;
    __asm__ __volatile__("" ::: "memory");   /* nudge: keeps the used store after the layer store,
                                              * the original's order */
    rec->pointer = pointer;
    mem_state.total_used += size;

    /* Skip the peak updates for a layer with no heap, unless it is the top layer. */
    if (layer_size != 0 || layer >= 7) {
        if (((unsigned int *)pointer)[-1] == pointer) {
            offset = pointer + size - (unsigned int)mem_state.heaps[layer];
            if (mem_state.peak[layer] < offset && layer_size != 0)
                mem_state.peak[layer] = offset;
        } else {
            if (mem_state.peak[layer] < layer_size) {
                next = layer_size + 1;
                mem_state.peak[layer] = next;
            }
        }
        if (mem_state.peak[layer] < mem_state.used[layer])
            mem_state.peak[layer] = mem_state.used[layer];
    }
    end = pointer + size;
    if (layer >= 7) {
        end = (unsigned int)mem_state.heaps[7];
        for (i = 0; i < 6; i++) {
            high = heap_state[7 + i];
            if (high < mem_state.peak[7 + i])
                high = mem_state.peak[7 + i];
            end += high;
        }
    }
    if (mem_state.high_water < end && layer != 6) {
        mem_state.high_water = end;
        mem_high_water_layer = layer;
        if (heap_state[layer] == 0 && heap_state[7] != 0)
            mem_state.peak[layer] = 1;
    }
}
