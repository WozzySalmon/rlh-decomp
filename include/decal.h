/* decal.h: the decal pool (decal_add 0x1deb98, decal_clear 0x1deb80,
 * decal_draw 0x1de6d0): 256 slots of 24 bytes (0x50d740) and 256 quads of
 * six 36-byte vertices (0x4fff40), used round-robin. Offsets from the
 * disassembly (verified); meanings inferred from decal_draw's note. */
#ifndef DECAL_H
#define DECAL_H
#include "rlh.h"
#include "maths.h"

typedef struct DecalVertex {
    RwV3d pos;                   /* +0x00 (verified) */
    unsigned char colour[4];     /* +0x0c blue, green, red, alpha: the colour's bytes 2, 1, 0, 3 (verified) */
    RwV3d normal;                /* +0x10 the Im3D vertex's normal; decal_add never sets it (inferred: RenderWare's
                                  * layout) */
    float u;                     /* +0x1c texture coordinate (verified) */
    float v;                     /* +0x20 (verified) */
} DecalVertex;                   /* 0x24 bytes */

typedef struct Decal {
    DecalVertex *vertices;       /* +0x00 its six vertices (verified) */
    void *texture;               /* +0x04 the particle texture's first word (verified) */
    unsigned char colour_a[4];   /* +0x08 the first colour as given (verified) */
    unsigned char colour_b[4];   /* +0x0c the second colour, copied only when one is given (verified) */
    float second_scale;          /* +0x10 2.0 when a second colour is given; decal_update takes 1/30 off it each update, the colour easing from colour_a to colour_b as it falls to 0 (verified) */
    unsigned char alpha;         /* +0x14 the first colour's fourth byte (verified) */
    char pad_15[3];              /* +0x15 rounds the record to 0x18 bytes (verified: nothing touches it) */
} Decal;                         /* 0x18 bytes */

extern Decal decal_slots[256] AT(0x50d740);
extern DecalVertex decal_vertices[256][6] AT(0x4fff40);
extern int decal_next AT(0x4107a0);   /* the slot the next decal takes (verified) */

void decal_add(RwV3d *position, int kind, RwV3d *normal, unsigned char *colour_a, float size, unsigned char *colour_b);   /* 0x1deb98 (args inferred) */
void decal_draw(void);   /* 0x1de6d0: draws the decal pool's quads */
void decal_update(void);   /* 0x1df058: fades each live decal's colour from colour_a to colour_b over the time second_scale counts down and writes it into the six vertices (verified) */
void decal_blend_state_set(void);   /* 0x1df250: sets the render states, steps the pool, then draws each run of live decals sharing a texture as triangles (verified) */
extern void *decal_draw_camera AT_ABS(0x3c1050);   /* the camera decal_draw sets the clip planes of and culls by: a copy of game_view (verified) */
void decal_clear(void);   /* 0x1deb80: memsets the 256 slots (0x1800 bytes) to 0 (verified) */
#endif
