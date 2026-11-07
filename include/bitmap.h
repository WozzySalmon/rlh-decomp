/* bitmap.h: the bitmap slots (bitmap_slot_load 0x1e0840, bitmap_slot_free
 * 0x1e09c0, bitmap_slots_free_all 0x1e0a40). */
#ifndef BITMAP_H
#define BITMAP_H
#include "rlh.h"

extern void *bitmap_slots[0x49] AT(0x3c1060);   /* a texture (RenderWare) per slot, 0 when empty (verified: the free routine; 0x49 slots from the port's notes) */

void RwTextureDestroy(void *texture);           /* library 0x247d10 */
void mem_layer_push(int layer, int a1);         /* 0x1bc7f0 */
void mem_layer_pop(int layer);                  /* 0x1bc848 */
void bitmap_slot_free(int slot, int layer);   /* 0x1e09c0 (args inferred) */

#endif
