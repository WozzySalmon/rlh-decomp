/* bolt.h: energy bolts (lightning ribbons): a pool of 0x90-byte records at
 * 0x313e50, with handles (generation high, slot low) and setters. Offsets
 * from the disassembly (verified); meanings from the port's notes. */
#ifndef BOLT_H
#define BOLT_H
#include "rlh.h"
#include "renderware.h"

typedef struct BoltColour { unsigned char rgba[4]; } BoltColour;

typedef struct Bolt {
    char unknown_00[0x40];
    RwV3d start;                 /* +0x40 (verified: bolt_set_endpoints) */
    RwV3d end;                   /* +0x4c (verified) */
    char unknown_58[0x04];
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
    char unknown_8c[0x04];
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
/* Four constant quads the bolt packet copies two of (colour tables chosen by the object's flag byte; contents open). */
extern BoltQuad bolt_draw_tables[4] AT(0x3e1c00);
extern int draw_mode AT(0x410fb4);               /* 3 sets draw_word_a to 0x20 in bolt_node_write_draw_params (verified use, role open) */
extern unsigned int draw_word_a AT(0x410fdc);    /* low half of the packet's last word (verified use, role open) */
extern unsigned int draw_word_b AT(0x410fe0);    /* high half (verified use, role open) */
void bolt_node_write_draw_params(void *object);   /* 0x185050: writes a GIF tag and the draw parameters into the current packet; the object's byte +0x28 holds the mode bits */
/* The arrays the bolt pipeline's instance step fills, one entry per bolt (verified: bolt_instance_setup). */
typedef struct BoltInstanceBuffers {
    unsigned char (*core_colour)[4];   /* +0x00 rgba bytes */
    unsigned char (*edge_colour)[4];   /* +0x04 */
    float (*start)[4];                 /* +0x08 start x y z, w = 1 on the last bolt of the list */
    float (*end)[4];                   /* +0x0c end x y z, w the bolt's random value */
    float (*params)[4];                /* +0x10 jitter, shape, step base, the half width scaled by what is left of the life */
} BoltInstanceBuffers;
/* The pipeline node whose object (node +0x2c) counts the bolts to fill. */
typedef struct BoltDrawObject { char unknown_00[0x04]; unsigned int count; } BoltDrawObject;   /* count +0x04 */
typedef struct BoltNode { char unknown_00[0x2c]; BoltDrawObject *object; } BoltNode;   /* object +0x2c */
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
    char unknown_08[0x68];
    struct WaveRing *prev;       /* +0x70 (verified) */
    struct WaveRing *next;       /* +0x74 (verified) */
} WaveRing;
typedef struct WaveSystem {
    char unknown_00[0x500];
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

#endif
