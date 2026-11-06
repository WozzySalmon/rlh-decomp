/* maths.h: the game's vectors, matrices and lookup tables. */
#ifndef MATHS_H
#define MATHS_H
#include "rlh.h"

/* RenderWare's matrix: four rows of a vector and a word (verified). The
 * game's own matrix code treats it as a 4x4 of floats: matrix_identity
 * writes 1.0 into pos_w (verified). */
typedef struct RwMatrix {
    RwV3d right; unsigned int flags;   /* +0x00; flags: RenderWare's */
    RwV3d up; unsigned int pad1;       /* +0x10 */
    RwV3d at; unsigned int pad2;       /* +0x20 */
    RwV3d pos; unsigned int pad3;      /* +0x30 */
} RwMatrix;

/* 2048-step tables of a turn, filled at boot by trig_tables_init 0x1b7780
 * (verified: the port's scripts/r5900/README.md). */
extern float sin_table[2048] AT(0x35e740);
extern float cos_table[2048] AT(0x360748);
extern float tan_table[2048] AT(0x362750);

void matrix_identity(RwMatrix *m);

#endif
