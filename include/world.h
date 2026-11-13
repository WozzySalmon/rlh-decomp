/* world.h: the level's world sections. Layout from the port's
 * docs/research/script-rules.md, "World sections". */
#ifndef WORLD_H
#define WORLD_H
#include "rlh.h"

#define WORLD_SECTIONS 30        /* sections 0..29 (verified) */
#define WORLD_BASE 31            /* the base world (verified) */

/* Section flags (+0x94, verified unless marked). */
#define SECTION_UNNEEDED 0x1     /* not needed this frame */
#define SECTION_NEEDED   0x2     /* needed (visible) */
#define SECTION_KEEP     0x4     /* keep loaded: a neighbour seen last frame */
#define SECTION_DRAWN    0x8     /* drawn this frame */
#define SECTION_SWAPPED  0x10    /* hidden by a portal swap */

typedef struct WorldSection {    /* 0xb0 bytes (verified) */
    char name[0x64];             /* +0x00 empty: an empty world, box +-500 */
    void *world;                 /* +0x64 the RenderWare world (BSP) when loaded */
    RwV3d box_min, box_max;      /* +0x68 bounding box (order inferred) */
    RwV3d centre;                /* +0x80 */
    int unknown_8c;              /* +0x8c open */
    float radius;                /* +0x90 radius x 1.1 */
    unsigned short flags;        /* +0x94 SECTION_*; read as a halfword by collision_trace_ray_surface */
    unsigned short unknown_96;   /* +0x96 open */
    int loaded;                  /* +0x98 */
    void *pool;                  /* +0x9c its memory pool */
    char unknown_a0[0x10];       /* +0xa0 open */
} WorldSection;

/* The 32 sections, indexed by section number (verified). */
extern WorldSection *world_sections AT(0x410978);

extern WorldSection section_slots[32] AT(0x3c49e0);   /* the block of section slots world_sections points at (verified: sections_state_init clears 0x1600 = 32 x 0xb0 bytes there and stores the pointer) */
void sections_state_init(void);   /* 0x1e8638: clears the 0x1600-byte section block at 0x3c49e0, points world_sections at it and flags its 30 sections SECTION_UNNEEDED (verified) */
void section_slot_init(char *name, int section, void *pool);   /* 0x1e8ca0: fills a section slot: flags 1, loaded 0, the pool, the name copied (or emptied when 0) (verified; the third argument is the slot's +0x9c field) */
int section_build(int section, int a1);   /* builds a section's world; the second argument 0 here (open) */
void section_build_if_unbuilt(int section);   /* 0x1e9148: builds the section when it is a valid index (not -1) and not loaded yet (verified) */
void sections_prepare_draw(void);   /* 0x1e9630: the section draw's render states (called by actor_draw_pass on pass 0; what it sets is open) */
void world_draw_translucent(void);   /* 0x1e9a98: the world's translucent draw: runs the section draw again for the sections drawn a second time (inferred from its section loop) */
void sections_update_draw(void);    /* 0x1e9698: the world sections' update and draw for one pass: render states, stream loads and their completion, then the additive section pass (verified: its calls; called by game state 0's draw callback 0x1b7068) */
void atomic_render_additive(void *world);   /* 0x1cff40: draws a world in the additive pass (called by section_render_additive, with the section's world) */
void *section_read_from_archive(int section);   /* 0x1eb3f0: reads the section's data from the level archive in place and returns the address of its own data/size pair at 0x410a08 (verified: w54, its words; the port's notes said the buffer address 0xdead5947) */

/* ---- the world's render pipelines (0x1526xx-0x1529xx; matching run, batch 25) ---- */
extern void *world_vu_code_array[32] AT(0x2cecc0);   /* the VU code pointers handed to the world material node (verified: 32 entries) */
void *world_matpipe_build(void);   /* 0x1526f0: the material pipeline (id 0x114), 0 on failure (verified) */
void *world_pipeline_build(void);   /* 0x152898: the world sector pipeline, 0 on failure (verified) */
int world_material_bridge(void *instance);   /* 0x151820: material callback slot 5 of the world pipeline; a0 is the pipeline's instance record (ModelInstance) and it returns 1 (verified: the definition reads a0 and sets v0) */
void world_init_hook(void);   /* 0x1b36b0: empty (verified) */

#endif
