/* bitmap_slot_free 0x1e09c0: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Frees the slot's texture inside memory layer `layer` and empties the slot; nothing happens if the slot is empty.
 */
#include "bitmap.h"

void bitmap_slot_free(int slot, int layer)
{
    if (bitmap_slots[slot]) {
        mem_layer_push(layer, 0);
        if (bitmap_slots[slot]) {
            RwTextureDestroy(bitmap_slots[slot]);
            bitmap_slots[slot] = 0;
        }
        mem_layer_pop(layer);
    }
}
