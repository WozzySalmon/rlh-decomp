/* bolt.h: energy bolts (lightning ribbons): a pool of 0x90-byte records at
 * 0x313e50, with handles (generation high, slot low) and setters. Offsets
 * from the disassembly (verified); meanings from the port's notes. */
#ifndef BOLT_H
#define BOLT_H
#include "rlh.h"
#include "renderware.h"

typedef struct BoltColour { unsigned char rgba[4]; } BoltColour;

typedef struct Bolt {
    char unknown_00[0x40];       /* +0x00 nothing in the game's code touches it (verified: bolt_spawn, bolts_update,
                                  * bolt_instance_setup, the bolt_set_* functions) */
    RwV3d start;                 /* +0x40 (verified: bolt_set_endpoints) */
    RwV3d end;                   /* +0x4c (verified) */
    char unknown_58[0x04];       /* +0x58 nothing in the game's code touches it (verified, as +0x00) */
    float step_base;             /* +0x5c (verified: bolt_set_step_base) */
    float jitter;                /* +0x60 (verified: bolt_set_jitter) */
    float shape;                 /* +0x64 (verified: bolt_set_shape) */
    float life;                  /* +0x68 seconds (verified) */
    float age;                   /* +0x6c 0 at spawn; bolts_update adds the time step; freed when life <= age (verified) */
    float random;                /* +0x70 random 0..1 set at spawn (verified; role open) */
    BoltColour core_colour;      /* +0x74 (verified) */
    BoltColour edge_colour;      /* +0x78 (verified) */
    float half_width;            /* +0x7c (verified) */
    int generation;              /* +0x80 the handle's high half; 0 when free (verified) */
    struct Bolt **prev_link;     /* +0x84 the pointer that points at this record: the pool's active head or the previous record's +0x88 (verified) */
    struct Bolt *next;           /* +0x88 next in the active list, or in the free list (verified) */
    char pad_8c[0x04];           /* +0x8c rounds the record to 0x90 bytes (inferred) */
} Bolt;

typedef struct BoltPool {
    Bolt *records;               /* +0x00 array of count records (verified) */
    int count;                   /* +0x04 (verified) */
    Bolt *free;                  /* +0x08 free list head (verified) */
    Bolt *active;                /* +0x0c active list head, newest first (verified) */
    int generation;              /* +0x10 last stamp issued, 1 to 0xffff (verified) */
    Bolt *draw_list;             /* +0x14 the list bolts_draw hands the pipeline (verified) */
    void *pipeline;              /* +0x18 the render pipeline for bolts (verified) */
} BoltPool;
/* The identity matrix bolts_draw rebuilds each frame and hands the pipeline (verified). */
extern RwMatrix bolt_matrix AT(0x41eab0);
/* A 128-bit packet word, low then high half. */
typedef struct BoltQuad { unsigned long long lo, hi; } BoltQuad;
/* Four constant quads the bolt packets copy two of (0 and 1, or 2 and 3 with the clipper flag; contents open).
 * Four globals, not one array (inferred, 2026-11-21): the original builds each one's address from scratch, where
 * an array lets GCC reach the second through the first's register. */
extern BoltQuad bolt_draw_table_0 AT(0x3e1c00);
extern BoltQuad bolt_draw_table_1 AT(0x3e1c10);
extern BoltQuad bolt_draw_table_2 AT(0x3e1c20);
extern BoltQuad bolt_draw_table_3 AT(0x3e1c30);
extern int draw_mode AT(0x410fb4);               /* 3 sets draw_word_a to 0x20 in bolt_node_write_draw_params (verified use, role open) */
extern unsigned int draw_word_a AT(0x410fdc);    /* low half of the packet's last word (verified use, role open) */
extern unsigned int draw_word_b AT(0x410fe0);    /* high half (verified use, role open) */
void bolt_node_write_draw_params(void *object);   /* 0x185050: writes a GIF tag and the draw parameters into the current packet; the object's byte +0x28 holds the mode bits */
/* The arrays the bolt pipeline's instance step fills, one entry per bolt (verified: bolt_instance_setup). */
typedef struct BoltInstanceBuffers {
    RwRGBA *core_colour;         /* +0x00 */
    RwRGBA *edge_colour;         /* +0x04 */
    float *start;                /* +0x08 four words a bolt: start x, y, z, and 1 (an int) on the last bolt of the list */
    float *end;                  /* +0x0c four a bolt: end x, y, z, the bolt's random value */
    float *params;               /* +0x10 four a bolt: jitter, shape, step base, the half width scaled by what is left of the life */
} BoltInstanceBuffers;
/* The pipeline node whose object (node +0x2c) counts the bolts to fill. */
typedef struct BoltDrawObject { char unknown_00[0x04];          /* +0x00 nothing reads it; only the count at +0x04 is used (verified:
                                  * bolt_instance_setup) */unsigned int count; } BoltDrawObject;   /* count +0x04 */
typedef struct BoltNode { char unknown_00[0x2c];          /* +0x00 the pipeline node's fields before the object pointer; unused (verified:
                                  * bolt_instance_setup) */BoltDrawObject *object; } BoltNode;   /* object +0x2c */
int bolt_instance_setup(BoltNode *node, BoltInstanceBuffers *buffers);   /* 0x185628: returns 1 */
int bolts_draw(void);                                         /* 0x186150: returns 0 */
extern BoltPool bolt_pool AT(0x313e50);

int bolt_spawn(void);                                         /* 0x185c58: a handle, 0 when the pool is full */
Bolt *bolt_ptr_from_handle(int handle);                       /* 0x185d48 */
void bolt_set_endpoints(int handle, RwV3d *start, RwV3d *end);   /* 0x185d98 */
void bolt_set_shape(int handle, float value);                 /* 0x185e00 */
void bolt_set_step_base(int handle, float value);             /* 0x185e30 */
void bolt_set_jitter(int handle, float value);                /* 0x185e60 */
void bolt_set_life(int handle, float value);                  /* 0x185e90 */
void bolt_set_core_colour(int handle, BoltColour *colour);    /* 0x185ec0 */
void bolt_set_edge_colour(int handle, BoltColour *colour);    /* 0x185ef8 */
void bolt_set_half_width(int handle, float value);            /* 0x185f30 */
void bolt_advance_timer(Bolt *bolt, float step);              /* 0x185f60 */
int bolts_update(float step);                                 /* 0x186098: returns 0 */

/* The shockwave rings (wave_update 0x186440, in a record at 0x3140f0). */
typedef struct WaveRing {
    float progress;              /* +0x00 0 to 1 (verified: wave_update) */
    float speed;                 /* +0x04 added each call (verified) */
    float offset;                /* +0x08 the fields from here as WaveParams (verified: wave_draw) */
    float steps;                 /* +0x0c */
    float scale_start;           /* +0x10 */
    float scale_end;             /* +0x14 */
    float scale_grow;            /* +0x18 */
    float alpha_start;           /* +0x1c */
    float alpha_end;             /* +0x20 */
    float wobble_amp;            /* +0x24 */
    float wobble_rate;           /* +0x28 */
    float model_alpha;           /* +0x2c */
    RwMatrix matrix;             /* +0x30 */
    struct WaveRing *prev;       /* +0x70 (verified) */
    struct WaveRing *next;       /* +0x74 (verified) */
} WaveRing;
typedef struct WaveSystem {
    char ring_records[0x500];    /* +0x000 the pool: ten ring records of 0x80 bytes, WaveRecord (verified:
                                  * wave_pool_init) */
    WaveRing *free;              /* +0x500 free list (verified) */
    WaveRing *active;            /* +0x504 active list (verified) */
} WaveSystem;
extern WaveSystem wave_system AT(0x3140f0);
void wave_draw(WaveRing *ring);   /* 0x1864c8 */
int wave_draw_all(void);   /* 0x1867c0: returns whatever RwRenderStateSet returns */
void wave_add_near(RwMatrix *m);   /* 0x186810 */
void wave_add_near_alt(RwMatrix *m);   /* 0x186918 */
void wave_add_far(RwMatrix *m);   /* 0x186a20 (weapon_area_fire calls it for a range of 10 or more) */
void wave_add_far_alt(RwMatrix *m);   /* 0x186b28 */

void *bolt_render_node_create(void);   /* 0x1857d0 */
void *bolt_pipeline_create_with_default_instance(void *node);   /* 0x185ae0 */
int bolt_pipeline_build(void);   /* 0x185bd0: 1 when the pipeline exists */
void bolt_pipeline_destroy(void);   /* 0x185c18 */
int bolts_init_pool(int count);   /* 0x185f70: 0 on success, 1 on failure */
int bolts_shutdown(void);   /* 0x186040: returns 0 */
void wave_pool_init(void);   /* 0x1863c8 */

/* The ring-wave effect model (0x3145f8): a word of the wave system 0x508 bytes in, past WaveSystem's declared fields; set by wave_pool_init, drawn by wave_draw. The game reaches it as the wave system's address plus 0x508 (verified: wave_draw keeps that address in a register across calls), so it is written that way. */
#define ring_wave_model (*(void **)((char *)&wave_system + 0x508))

/* The bolt node's five cluster definitions, built from the library's PS2 clusters (rgba, user1 to user4) by bolt_render_node_create (verified). */
extern Ps2ClusterDef bolt_cluster_rgba AT(0x41eaf0);
extern Ps2ClusterDef bolt_cluster_user1 AT(0x41eb00);
extern Ps2ClusterDef bolt_cluster_user2 AT(0x41eb10);
extern Ps2ClusterDef bolt_cluster_user3 AT(0x41eb20);
extern Ps2ClusterDef bolt_cluster_user4 AT(0x41eb30);
extern void *bolt_vu_code_array[32] AT(0x313dd0);   /* the VU code pointers handed to the node (verified: 32 entries) */
int bolt_node_render(struct ModelInstance *instance);   /* 0x1851a0 (callback address, slot 5): takes the instance in a0 and returns 1 (verified: the words) */

/* A whole ring record as the wave_add_* functions copy it (0x80 bytes, verified from the 128-byte template copies; WaveRing above stops at +0x78). */
typedef struct WaveRecord {
    float progress;              /* +0x00 0 when added (verified) */
    float speed;                 /* +0x04 the fields from here as WaveParams, copied from the template (verified:
                                  * wave_draw) */
    float offset;                /* +0x08 */
    float steps;                 /* +0x0c */
    float scale_start;           /* +0x10 */
    float scale_end;             /* +0x14 */
    float scale_grow;            /* +0x18 */
    float alpha_start;           /* +0x1c */
    float alpha_end;             /* +0x20 */
    float wobble_amp;            /* +0x24 */
    float wobble_rate;           /* +0x28 */
    float model_alpha;           /* +0x2c */
    RwMatrix matrix;             /* +0x30 the caller's matrix, copied by value (verified) */
    WaveRing *prev;              /* +0x70 (verified) */
    WaveRing *next;              /* +0x74 (verified) */
    int pad_78[2];               /* +0x78 rounds the record to 0x80 bytes; copied with the template, never read
                                  * (inferred) */
    long align8[0];              /* makes the struct copy 8-byte loads (trial lesson) */
} WaveRecord;
/* The four 0x80-byte ring templates the wave_add_* functions copy a fresh ring from (verified addresses; contents open). */
extern WaveRecord wave_template_near AT(0x313ef0);       /* wave_add_near */
extern WaveRecord wave_template_near_alt AT(0x313f70);   /* wave_add_near_alt */
extern WaveRecord wave_template_far AT(0x313ff0);        /* wave_add_far */
extern WaveRecord wave_template_far_alt AT(0x314070);    /* wave_add_far_alt */

/* The fields wave_draw reads from a ring (offsets from the disassembly, verified; roles inferred from how the draw uses them). */
typedef struct WaveParams {
    float progress;              /* +0x00 0 to 1 */
    float speed;                 /* +0x04 */
    float offset;                /* +0x08 the draw starts this far down the ring's local y (negated) */
    float steps;                 /* +0x0c the draw steps through 1/steps copies */
    float scale_start;           /* +0x10 copy scale at the first copy... */
    float scale_end;             /* +0x14 ...and at the last */
    float scale_grow;            /* +0x18 extra scale per progress */
    float alpha_start;           /* +0x1c x255 */
    float alpha_end;             /* +0x20 x255 */
    float wobble_amp;            /* +0x24 the sine wobble's size */
    float wobble_rate;           /* +0x28 the sine's rate over progress */
    float model_alpha;           /* +0x2c given to model_set_alpha */
    RwMatrix matrix;             /* +0x30 */
} WaveParams;

#endif
