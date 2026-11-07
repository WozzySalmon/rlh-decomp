/* matanim.h: material animations (texture flips, UV scrolls, colour
 * scrolls) per world section, updated every tick. Offsets are from the
 * disassembly (verified) unless marked. */
#ifndef MATANIM_H
#define MATANIM_H
#include "rlh.h"
#include "world.h"
#include "actor.h"

#define MATANIM_SECTIONS 32
#define MATANIM_ENTRIES  16     /* per section and table */

/* A texture flip (0x54 bytes), table 0x2b8bf0: 16 per section. */
typedef struct MatanimFlip {
    void *texture;               /* +0x00 the texture whose raster is swapped; 0 = free entry */
    void *rasters[16];           /* +0x04 the frames (count of them used) */
    unsigned char count;         /* +0x44 frames */
    char unknown_45[3];
    float period;                /* +0x48 updates per frame (modes 1) or between random flickers (2, 3), converted to an integer */
    char unknown_4c[4];
    unsigned char state;         /* +0x50 1 cycle, 2 wait for a random flicker, 3 flicker through the frames, 5-8 hold (counts up), 9 reset to frame 0 (inferred names, verified branches) */
    unsigned char index;         /* +0x51 current frame in state 3 */
    char unknown_52[2];
} MatanimFlip;
extern MatanimFlip matanim_flips[MATANIM_SECTIONS][MATANIM_ENTRIES] AT(0x2b8bf0);

/* A UV scroll (0x1c bytes), table 0x2c7400: 16 per section. */
typedef struct MatanimUv {
    unsigned short mode;         /* +0x00 1 add, 2 subtract, else unused */
    char unknown_02[2];
    float du, dv;                /* +0x04 / +0x08 per-move step */
    float u, v;                  /* +0x0c / +0x10 current offset, kept modulo 8 */
    unsigned short delay_min;    /* +0x14 0: moves every update; else the least wait between moves */
    unsigned short delay_range;  /* +0x16 random extra wait (0 none) */
    unsigned short countdown;    /* +0x18 the next wait; moves when update_counter divides by it (as written) */
    char unknown_1a[2];
} MatanimUv;
extern MatanimUv matanim_uvs[MATANIM_SECTIONS][MATANIM_ENTRIES] AT(0x2c7400);

/* A colour scroll (0x20 bytes), table 0x2cac00: 16 per section. */
typedef struct MatanimRgb {
    unsigned short mode;         /* +0x00 1 add, 2 subtract, 3 follow a light's colour */
    char unknown_02[2];
    float r, g, b;               /* +0x04 / +0x08 / +0x0c current colour, kept in 0..1 */
    float dr, dg, db;            /* +0x10 / +0x14 / +0x18 step per update */
    Actor *light;                /* +0x1c mode 3: the light actor (0 none) */
} MatanimRgb;
extern MatanimRgb matanim_rgbs[MATANIM_SECTIONS][MATANIM_ENTRIES] AT(0x2cac00);

/* Cleared by matanim_update each tick before the updates; role open (nothing in this batch reads it). */
extern int matanim_update_marker AT(0x40f96c);

void matanim_flip_update(void);   /* 0x14fbe0 */
void matanim_uv_update(void);     /* 0x151278 */
void matanim_rgb_update(void);    /* 0x1514b8 */
void matanim_update(void);        /* 0x1517f8 */

void RwTextureSetRaster(void *texture, void *raster);   /* 0x247dc8 */

#endif
