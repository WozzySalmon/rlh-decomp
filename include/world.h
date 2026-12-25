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
#define SECTION_PORTAL_DRAWN 0x20   /* the portal draw (sections_draw_portals) drew it this frame; world_draw_translucent clears it (verified: the flag word's bit; name inferred) */

typedef struct WorldSection {    /* 0xb0 bytes (verified) */
    char name[0x64];             /* +0x00 empty: an empty world, box +-500 */
    void *world;                 /* +0x64 the RenderWare world (BSP) when loaded */
    RwV3d box_min, box_max;      /* +0x68 bounding box (order inferred) */
    RwV3d centre;                /* +0x80 */
    int pad_8c;                  /* +0x8c the fourth word of centre's 16 bytes (inferred) */
    float radius;                /* +0x90 radius x 1.1 */
    unsigned short flags;        /* +0x94 SECTION_*; read as a halfword by collision_trace_ray_surface */
    unsigned short pad_96;       /* +0x96 pads after the halfword flags (inferred) */
    int loaded;                  /* +0x98 */
    void *pool;                  /* +0x9c its memory pool */
    int build_bytes;             /* +0xa0 the bytes the section's build took: the memory layer's growth across section_build, cleared by section_slot_init (verified use) */
    char pad_a4[0x0c];           /* +0xa4 pads the slot to 0xb0 bytes (inferred) */
} WorldSection;

/* The 32 sections, indexed by section number (verified). */
extern WorldSection *world_sections AT(0x410978);

extern WorldSection section_slots[32] AT(0x3c49e0);   /* the block of section slots world_sections points at (verified: sections_state_init clears 0x1600 = 32 x 0xb0 bytes there and stores the pointer) */
void sections_state_init(void);   /* 0x1e8638: clears the 0x1600-byte section block at 0x3c49e0, points world_sections at it and flags its 30 sections SECTION_UNNEEDED (verified) */
void section_slot_init(char *name, int section, void *pool);   /* 0x1e8ca0: fills a section slot: flags 1, loaded 0, the pool, the name copied (or emptied when 0) (verified; the third argument is the slot's +0x9c field) */
int section_build(int section, int a1);   /* builds a section's world; the second argument 0 here (open) */
void section_build_if_unbuilt(int section);   /* 0x1e9148: builds the section when it is a valid index (not -1) and not loaded yet (verified) */
extern int section_stream_pending AT(0x41097c);   /* 1 while a section's stream read is in flight, else 0 (verified: set by section_request_stream_load, cleared by section_stream_load_done) */
extern int section_stream_section AT(0x410980);   /* the section that read is for; -1 when none (verified) */
void section_stream_load_done(int arg1, int arg2);   /* 0x1e8488: the stream read's completion callback: prints, builds the section being streamed (the two arguments sit on its stack and their address is passed on), clears section_stream_pending and sets section_stream_section to -1 (verified) */
void section_request_stream_load(int section);   /* 0x1e84e0: finds the section's record in level_section_records (id at word 2, offset at word 3, size at word 4) and, when it has a range, starts a stream read of it from the state's level file with section_stream_load_done as the callback (verified) */
int section_stream_load_pending(void);   /* 0x1e8608: section_stream_pending: 1 while a section stream read is in flight (verified) */
void sections_prepare_draw(void);   /* 0x1e9630: the section draw's render states (called by actor_draw_pass on pass 0; what it sets is open) */
void world_draw_translucent(void);   /* 0x1e9a98: the world's translucent draw: runs the section draw again for the sections drawn a second time (inferred from its section loop) */
void sections_update_draw(void);    /* 0x1e9698: the world sections' update and draw for one pass: render states, stream loads and their completion, then the additive section pass (verified: its calls; called by game state 0's draw callback 0x1b7068) */
void section_remove_clumps(int section);   /* 0x1e8e60: removes every clump from the section's world (verified) */
extern void *found_section_clump AT(0x4112f8);   /* the clump clump_find_any_cb found; section_remove_clumps clears it before each search (verified) */
void *clump_find_any_cb(void *clump, void *data) AT_FN(0x1e8e50);   /* the last routine in section_remove_lights's export range (0x1e8e50): stores the clump in found_section_clump and returns 0, so RpWorldForAllClumps stops at the first clump (verified: disassembly) */
void section_render_additive(int section);   /* 0x1e9448: draws the section's world in the additive pass with the game's view (verified) */
void sections_mark_visible(int section);   /* 0x1e9c98: marks the sections visible from the given one (the camera's section); the caller sections_prepare_draw passes camera_section's result when it is not -1 (inferred: the call site; what it marks is open) */
void sections_draw_portals(int section);   /* 0x1e9818: draws a section's translucent geometry and, through the door portals that join it to a section not yet drawn, those neighbours first; marks each SECTION_PORTAL_DRAWN (verified: the words; the argument is a section number, 31 and up are ignored) */
void atomic_render_additive(void *world);   /* 0x1cff40: draws a world in the additive pass (called by section_render_additive, with the section's world) */
void *section_read_from_archive(int section);   /* 0x1eb3f0: reads the section's data from the level archive in place and returns the address of its own data/size pair at 0x410a08 (verified: w54, its words; the port's notes said the buffer address 0xdead5947) */

/* ---- the world's render pipelines (0x1526xx-0x1529xx; matching run, batch 25) ---- */
extern void *world_vu_code_array[32] AT(0x2cecc0);   /* the VU code pointers handed to the world material node (verified: 32 entries) */
void *world_matpipe_build(void);   /* 0x1526f0: the material pipeline (id 0x114), 0 on failure (verified) */
void *world_pipeline_build(void);   /* 0x152898: the world sector pipeline, 0 on failure (verified) */
int world_material_bridge(void *instance);   /* 0x151820: material callback slot 5 of the world pipeline; a0 is the pipeline's instance record (ModelInstance) and it returns 1 (verified: the definition reads a0 and sets v0) */
void world_init_hook(void);   /* 0x1b36b0: empty (verified) */

#endif
