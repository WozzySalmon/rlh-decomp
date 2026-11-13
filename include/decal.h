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
    char unknown_10[0x0c];
    float u;                     /* +0x1c texture coordinate (verified) */
    float v;                     /* +0x20 (verified) */
} DecalVertex;                   /* 0x24 bytes */

typedef struct Decal {
    DecalVertex *vertices;       /* +0x00 its six vertices (verified) */
    void *texture;               /* +0x04 the particle texture's first word (verified) */
    unsigned char colour_a[4];   /* +0x08 the first colour as given (verified) */
    unsigned char colour_b[4];   /* +0x0c the second colour, copied only when one is given (verified) */
    float second_scale;          /* +0x10 2.0 when a second colour is given (verified; role open) */
    unsigned char alpha;         /* +0x14 the first colour's fourth byte (verified) */
    char unknown_15[3];
} Decal;                         /* 0x18 bytes */

extern Decal decal_slots[256] AT(0x50d740);
extern DecalVertex decal_vertices[256][6] AT(0x4fff40);
extern int decal_next AT(0x4107a0);   /* the slot the next decal takes (verified) */

void decal_add(RwV3d *position, int kind, RwV3d *normal, unsigned char *colour_a, unsigned char *colour_b, float size);   /* 0x1deb98 (args inferred) */
void decal_draw(void);   /* 0x1de6d0: draws the decal pool's quads */
void decal_clear(void);   /* 0x1deb80: memsets the 256 slots (0x1800 bytes) to 0 (verified) */
#endif
