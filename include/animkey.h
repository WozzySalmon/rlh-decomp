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

/* RenderWare's standard hierarchical-animation key (RpHAnimStdKeyFrame),
 * 0x30 bytes (verified from the stack layout in anim_compressed_key_add). */
typedef struct StdKeyFrame {
    void *prev;                  /* +0x00 not read here (inferred) */
    float time;                  /* +0x04 */
    float quat[4];               /* +0x08 x y z w */
    float trans[3];              /* +0x18 */
    char pad_24[0x0c];           /* +0x24 open */
} StdKeyFrame;
void RpHAnimStdKeyFrameAdd(StdKeyFrame *out, StdKeyFrame *a, StdKeyFrame *b) AT(0x214878);

void anim_compressed_key_add(CompressedKey *out, CompressedKey *a, CompressedKey *b);   /* 0x1d2048 */

#endif
