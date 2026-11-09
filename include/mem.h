/* mem.h: the game's memory heap, its layers and the allocation tracking
 * table (src/mem_*). State at 0x364f28 (verified offsets from the
 * disassembly; roles inferred). Layers 0..12; layer 6 is the main heap;
 * layer sizes are heap_state[] (save.h, 0x364ef0). */
#ifndef MEM_H
#define MEM_H
#include "rlh.h"
#include "save.h"

/* A heap block: a 16-byte header before the payload (verified). */
typedef struct MemBlock {
    struct MemBlock *prev;       /* +0x00 the block before it in address order (verified) */
    struct MemBlock *next;       /* +0x04 the block after it (verified) */
    unsigned int size;           /* +0x08 header and payload, a multiple of 16 (verified) */
    void *data;                  /* +0x0c the payload address while in use, 0 when free (verified) */
} MemBlock;

/* One record of the tracking hash table (12 bytes, 18000 of them; verified). */
typedef struct MemTrackRec {
    unsigned int pointer;        /* +0x00 the allocation, 0 = empty slot */
    unsigned int size;           /* +0x04 */
    int layer;                   /* +0x08 the layer it came from */
} MemTrackRec;

#define MEM_TRACK_SLOTS 18000
#define MEM_LAYERS 13

typedef struct MemState {
    MemTrackRec *table;          /* +0x00 the tracking table (verified) */
    char unknown_04[8];
    unsigned int total_used;     /* +0x0c bytes tracked as in use (verified) */
    unsigned int used[MEM_LAYERS];   /* +0x10 bytes in use per layer (verified) */
    unsigned int count;          /* +0x44 live tracked allocations (verified) */
    unsigned int high_water;     /* +0x48 highest end address / total seen, see mem_tracking_add (inferred) */
    unsigned int count_peak;     /* +0x4c most live allocations (inferred) */
    int stack_depth;             /* +0x50 mem_layer_push depth (verified) */
    int layer_stack[5];          /* +0x54 the layers pushed (verified) */
    MemBlock *main_heap;         /* +0x68 layer 6's heap (verified: mem_main_heap_alloc) */
    MemBlock *heaps[MEM_LAYERS]; /* +0x6c each layer's heap (verified) */
    char unknown_a0[0x34];
    int layer_counter[MEM_LAYERS];   /* +0xd4 cleared by mem_layer_push for layers above 0 (verified; role open) */
    unsigned int peak[MEM_LAYERS];   /* +0x108 per-layer high marks (inferred) */
    char unknown_13c[4];
    unsigned int fallback_total; /* +0x140 bytes that fell back to layer 0 (verified) */
} MemState;
extern MemState mem_state AT(0x364f28);

extern int mem_in_alloc AT(0x41031c);        /* 1 while mem_heap_alloc_zeroed runs (verified) */
extern int mem_hash_shift AT(0x4104d0);      /* the tracking hash's shift of the pointer's high half (verified use) */
extern int mem_high_water_layer AT(0x4104d4);   /* the layer that last raised high_water (verified) */
extern int mem_current_layer AT(0x4112b8);   /* the layer allocations come from (verified) */


void *mem_block_claim(MemBlock *block, unsigned int size, MemBlock **out);   /* 0x1baef0 */
MemBlock *mem_find_free_block(MemBlock *heap, unsigned int size, int align); /* 0x1baf58 */
void mem_block_release(MemBlock *block);                    /* 0x1bb008 */
void *mem_heap_alloc_zeroed(MemBlock *heap, unsigned int size, int align);   /* 0x1bb0a0 */
void *mem_heap_free_checked(void *pointer);                 /* 0x1bb118: 0 when freed */
void *mem_main_heap_alloc(int size, int align);             /* 0x1bb2d0 */
void mem_main_heap_free(void *pointer);                     /* 0x1bb300 */
void *mem_layer_alloc(int layer, unsigned int size, int align);   /* 0x1bb420 */
void *mem_layer_free(void *pointer);                        /* 0x1bb460 */
MemTrackRec *mem_tracking_find(unsigned int pointer, unsigned int key);   /* 0x1bb4e0 */
void mem_tracking_add(unsigned int pointer, unsigned int size, int layer);   /* 0x1bb570 */
int mem_tracking_remove(unsigned int pointer);              /* 0x1bb758: the layer, 13 if unknown */
void *mem_alloc_tracked(int size);                          /* 0x1bb7c8: 16-aligned from the current layer (layer 0 if that fails), recorded in the tracking table (verified: src/mem_alloc_tracked.c) */
unsigned int mem_layer_push(int layer, int a1);             /* 0x1bc7f0: returns the layer's bytes in use */
unsigned int mem_layer_pop(int layer);                      /* 0x1bc848: returns the layer's bytes in use */

void *menu_alloc(int size);                                  /* 0x1ae3e0: the export's name; memory from the current layer (inferred) */
void mem_free_any(void *pointer);                           /* 0x1ae3d8 (role inferred from matanim_load: frees a menu_alloc block) */
void *mem_realloc_tracked(void *block, int size);   /* 0x1bb8e8 (arguments from automap_build_rooms; roles inferred) */
#endif
