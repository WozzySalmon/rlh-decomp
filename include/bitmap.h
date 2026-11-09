/* bitmap.h: the bitmap slots (bitmap_slot_load 0x1e0840, bitmap_slot_free
 * 0x1e09c0, bitmap_slots_free_all 0x1e0a40). */
#ifndef BITMAP_H
#define BITMAP_H
#include "rlh.h"
#include "mem.h"

/* Also the growth effect's texture table (biogrowth_update indexes it; verified, same address 0x3c1060). */
extern void *bitmap_slots[0x49] AT(0x3c1060);   /* a texture (RenderWare) per slot, 0 when empty (verified: the free routine; 0x49 slots from the port's notes) */

void RwTextureDestroy(void *texture);           /* library 0x247d10 */
void bitmap_slot_free(int slot, int layer);   /* 0x1e09c0 (args inferred) */

void bitmap_slot_load_default(char *name, int a1, int slot);   /* 0x1e09a8: bitmap_slot_load into memory layer 7 with the chunk and extra 0 (verified: disassembly) */
#endif
