/* animkey.h: the compressed animation key (anim_compressed_key_interpolate,
 * anim_compressed_key_to_matrix). */
#ifndef ANIMKEY_H
#define ANIMKEY_H
#include "rlh.h"

typedef struct CompressedKey {
    char unknown_00[0x04];
    float time;                  /* +0x04 the key's time (verified: interpolate stores the blend time here) */
    short quat[4];               /* +0x08 rotation quaternion, steps of 1/16384 (verified) */
    short trans[3];              /* +0x10 translation, steps of 1/1024 (inferred) */
    short pad_16;                /* +0x16 open */
} CompressedKey;

/* The matrix the key is turned into: four rows of four floats. */
typedef struct KeyMatrix {
    float row[4][4];
} KeyMatrix;

#endif
