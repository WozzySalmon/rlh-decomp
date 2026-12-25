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
    unsigned int data;           /* +0x0c the payload address while in use, 0 when free (verified) */
} MemBlock;

/* One record of the tracking hash table (12 bytes, 18000 of them; verified). */
/* The layer's own type and the pointer's are verified: mem_tracking_add's loads pass the stores to them, which GCC does
 * only for another type than theirs. The enum's names are ours. */
typedef enum MemLayer { MEM_LAYER_MAIN = 6, MEM_LAYER_UNTRACKED = 13 } MemLayer;
typedef struct MemTrackRec {
    void *pointer;               /* +0x00 the allocation, 0 = empty slot */
    unsigned int size;           /* +0x04 */
    MemLayer layer;              /* +0x08 the layer it came from */
} MemTrackRec;

#define MEM_TRACK_SLOTS 18000
#define MEM_LAYERS 13

typedef struct MemState {
    MemTrackRec *table;          /* +0x00 the tracking table (verified) */
    unsigned int heap_low;       /* +0x04 the heap area's lowest address, the report's "lo:" (inferred from
                                  * mem_report_usage's format string; roles of the rest open) */
    unsigned int largest_heap_size;   /* +0x08 what mem_probe_largest_heap_size found; the main heap is
                                       * this less 16384 bytes (verified: mem_system_init stores it) */
    unsigned int total_used;     /* +0x0c bytes tracked as in use (verified) */
    unsigned int used[MEM_LAYERS];   /* +0x10 bytes in use per layer (verified) */
    unsigned int count;          /* +0x44 live tracked allocations (verified) */
    unsigned int high_water;     /* +0x48 highest end address / total seen, see mem_tracking_add (inferred) */
    unsigned int count_peak;     /* +0x4c most live allocations (inferred) */
    int stack_depth;             /* +0x50 mem_layer_push depth (verified) */
    int layer_stack[5];          /* +0x54 the layers pushed (verified) */
    MemBlock *main_heap;         /* +0x68 layer 6's heap (verified: mem_main_heap_alloc) */
    MemBlock *heaps[MEM_LAYERS]; /* +0x6c each layer's heap (verified) */
    char unknown_a0[0x34];       /* +0xa0 13 words between heaps and layer_counter; nothing reads or writes them by
                                  * name (verified) */
    int layer_counter[MEM_LAYERS];   /* +0xd4 cleared by mem_layer_push for layers above 0 (verified; role open) */
    unsigned int peak[MEM_LAYERS];   /* +0x108 per-layer high marks (inferred) */
    int per_level_heaps;         /* +0x13c nonzero: the level's memory is laid out per level (verified: the
                                  * load that picks mem_layers_reset_for_level's path). The same word stream.h
                                  * names stream_buffer_per_level at 0x365064; mem_heap_init sets it to 1,
                                  * the original's only writer, and nothing clears it (verified). Name inferred. */
    unsigned int fallback_total; /* +0x140 bytes that fell back to layer 0 (verified) */
    MemBlock *texture_heap;      /* +0x144 the 32 MB texture area claimed from the main heap, 0 until mem_layers_reset_for_level makes it (inferred); the struct is 0x148 bytes (mem_system_init clears 328) */
} MemState;
extern MemState mem_state AT(0x364f28);

extern int mem_in_alloc AT(0x41031c);        /* 1 while mem_heap_alloc_zeroed runs (verified) */
extern int mem_hash_shift AT(0x4104d0);      /* the tracking hash's shift of the pointer's high half (verified use) */
extern int mem_high_water_layer AT(0x4104d4);   /* the layer that last raised high_water (verified) */
extern int mem_current_layer AT(0x4112b8);   /* the layer allocations come from (verified) */
extern const char mem_report_format[] AT_ABS(0x3fa738);   /* the report line mem_report_usage formats (verified: its bytes, in .rodata) */
extern char mem_peak_over_mark[] AT_ABS(0x4104e0);  /* "+", the mark after a layer whose high mark passed its size (verified: its bytes) */
extern char mem_peak_within_mark[] AT_ABS(0x4104e8);   /* " ", the same for a layer within its size (verified: its bytes) */


void *mem_block_claim(MemBlock *block, unsigned int size, MemBlock **out);   /* 0x1baef0 */
MemBlock *mem_find_free_block(MemBlock *heap, unsigned int size, int align, int unused); /* 0x1baf58: every caller passes
    unused = 0, which it never reads (verified: a3 is overwritten by its second instruction; the parameter's role is open) */
void mem_block_release(MemBlock *block);                    /* 0x1bb008 */
void *mem_heap_alloc_zeroed(MemBlock *heap, unsigned int size, int align);   /* 0x1bb0a0 */
void *mem_heap_free_checked(void *pointer);                 /* 0x1bb118: 0 when freed */
void *mem_main_heap_alloc(int size, int align);             /* 0x1bb2d0 */
void *mem_main_heap_free(void *pointer);                    /* 0x1bb300 */
void *mem_layer_alloc(int layer, unsigned int size, int align);   /* 0x1bb420 */
void *mem_layer_free(void *pointer);                        /* 0x1bb460 */
MemTrackRec *mem_tracking_find(unsigned int pointer, unsigned int key);   /* 0x1bb4e0 */
void mem_tracking_add(unsigned int pointer, unsigned int size, int layer);   /* 0x1bb570 */
int mem_tracking_remove(unsigned int pointer);              /* 0x1bb758: the layer, 13 if unknown */
void *mem_alloc_tracked(int size);                          /* 0x1bb7c8: 16-aligned from the current layer (layer 0 if that fails), recorded in the tracking table (verified: src/mem_alloc_tracked.c) */
unsigned int mem_layer_push(int layer, int a1);             /* 0x1bc7f0: returns the layer's bytes in use */
unsigned int mem_layer_pop(int layer);                      /* 0x1bc848: returns the layer's bytes in use */

void *mem_heap_realloc(MemBlock *heap, void *pointer, unsigned int size);   /* 0x1bb150: resizes in place if it can, else moves and zero-fills the new tail; null pointer = allocate (inferred) */
void *mem_heap_calloc(MemBlock *heap, unsigned int count, unsigned int size);   /* 0x1bb298: zeroed, 16-aligned (inferred) */
void *mem_main_heap_realloc(void *pointer, int size);       /* 0x1bb320 (inferred) */
void *mem_main_heap_calloc(int count, int size);            /* 0x1bb350 (inferred) */
void *mem_layer_realloc(int layer, void *pointer, unsigned int size);   /* 0x1bb480 */
void *mem_layer_calloc(int layer, unsigned int count, unsigned int size);   /* 0x1bb4b0 */
void *mem_calloc_tracked(int count, int size);              /* 0x1bb9d8: zeroed array from the current layer, tracked (inferred) */
void *mem_alloc_aligned_tracked(int align, int size);       /* 0x1bbab0 (inferred) */
void mem_heap_init(MemBlock *heap, unsigned int size);      /* 0x1baec8: one free block of `size`; sets the heap-ready flag (inferred) */
MemBlock *mem_layer_create(int layer, unsigned int size, int align);   /* 0x1bb380: allocates the layer's heap from the main heap (alignment 64 for layer 1), stores and returns it (inferred) */
int mem_probe_largest_heap_size(void);                      /* 0x1bbb90: binary search of what memalign will give (inferred) */
void mem_system_init(int create_layers);                    /* 0x1bbc10 (the argument's role inferred) */
void mem_layers_reset_for_level(const int *level_sizes);    /* 0x1bbd68: sizes (x1000) of layers 7..12 are level_sizes[7..12] (inferred); level_data_load passes the level header's word 0x58, relocated */
void mem_hooks_init(void);                                  /* 0x1bbf28 */
void mem_report_usage(void);                                /* 0x1bbf98: prints the heap report every call its counter lets through; nothing in the game's code raises that counter (verified) */

/* The four allocator functions the renderer calls (verified: mem_hooks_init sets them; mem_heap_realloc calls alloc). */
typedef struct RenderAllocHooks {
    void *(*alloc)(unsigned int size);                       /* +0x00 malloc (verified) */
    void (*release)(void *memory);                           /* +0x04 free (verified) */
    void *(*resize)(void *memory, unsigned int size);        /* +0x08 realloc (inferred) */
    void *(*alloc_zeroed)(unsigned int count, unsigned int size);   /* +0x0c calloc (verified) */
} RenderAllocHooks;
extern RenderAllocHooks render_alloc_hooks AT_ABS(0x462a70);
void render_free_texture_chain(MemBlock *chain);            /* 0x1bc880: frees the payload of each block of a chain through mem_free_tracked (inferred) */
void mem_layer_destroy(int layer);                          /* 0x1bb3d8 (argument only; the rest of the function not read) */
void render_layers_free(void);                              /* 0x1bc8c8: frees the level's texture layers 7..12 (or the shared 32 MB block) and clears their heap pointers (inferred) */
MemBlock *render_layers_reset(int size);                    /* 0x1bc980: returns the new heap (the words leave it in v0; no caller reads it); frees layers 8..12 and makes layer 8 again with `size` bytes, 64-aligned (inferred) */
void render_layers_rebuild(void);                           /* 0x1bca38: recreates layers 8..12 at their heap_state sizes, unless the shared block is in use (inferred) */
extern MemBlock *render_layer_8_heap AT(0x4104ec);          /* the heap render_layers_reset made for layer 8; render_layers_rebuild frees it (inferred) */
void *menu_alloc(int size);                                  /* 0x1ae3e0: the export's name; memory from the current layer (inferred) */
void mem_free_any(void *pointer);                           /* 0x1ae3d8 (role inferred from matanim_load: frees a menu_alloc block) */
void *mem_realloc_tracked(void *block, int size);   /* 0x1bb8e8 (arguments from automap_build_rooms; roles inferred) */
#endif
