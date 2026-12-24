/* animkey.h: the compressed animation key (anim_compressed_key_interpolate,
 * anim_compressed_key_to_matrix). */
#ifndef ANIMKEY_H
#define ANIMKEY_H
#include "rlh.h"

typedef struct CompressedKey {
    /* +0x00 the previous key of the same bone, 0 for none; an index on the stream (verified: the stream callbacks
     * turn it to and from one, and anim_compress_keys copies the source key's index). */
    struct CompressedKey *prev;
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
void RpHAnimStdKeyFrameAdd(StdKeyFrame *out, StdKeyFrame *a, StdKeyFrame *b);
void RpHAnimStdKeyFrameMulRecip(StdKeyFrame *a, StdKeyFrame *b);   /* 0x214708: arguments from the call (verified) */

/* A key's numbers as whole words, as VU0 converts them. */
typedef struct KeyWords {
    int quat[4];                 /* +0x00 */
    int trans[3];                /* +0x10 */
    float time;                  /* +0x1c */
} KeyWords;

/* The block on the stack that the VU0 blends read and leave their result in (anim_compressed_key_interpolate and
 * anim_compressed_key_blend; verified: the stores and the VU0 loads). */
typedef struct KeyBlend {
    KeyWords a, b;               /* +0x00, +0x20 the two keys; the result over a */
    float quat_step, trans_step; /* +0x40 what one step of the keys' fixed point is worth */
    float zero;                  /* +0x48 */
    float time;                  /* +0x4c the blend's time, or its weight */
    float quat_steps, trans_steps;   /* +0x50 the steps in 1.0 */
    float zeros[2];              /* +0x58 */
} __attribute__((aligned(16))) KeyBlend;

void anim_compressed_key_add(CompressedKey *out, CompressedKey *a, CompressedKey *b);   /* 0x1d2048 */


void anim_compressed_key_to_matrix(KeyMatrix *out, CompressedKey *key);   /* 0x1d2e38: the scheme's key-to-matrix callback */
void anim_compressed_key_interpolate(CompressedKey *out, CompressedKey *a, CompressedKey *b, float t);   /* 0x1d2578 */
void anim_compressed_key_blend(CompressedKey *out, CompressedKey *a, CompressedKey *b, float t) AT_FN(0x1d2388);   /* the scheme's blend callback: interpolate's blend with t as the weight (unnamed in the export; written in anim_compressed_key_add.c) */
void anim_compressed_key_mul_recip(CompressedKey *a, CompressedKey *b);   /* 0x1d2770: a and b are decoded, multiplied by the reciprocal and packed back (verified) */
int RtAnimRegisterInterpolationScheme(void *scheme);         /* 0x216568: the scheme table (id, key size, eight callbacks); the result is passed on (inferred) */
void *RtAnimAnimationCreate(int scheme, int count, int flags, float duration);   /* 0x216a10: a new RtAnim animation with room for count keys of the given interpolation scheme (arguments verified from the call: a0 = 2, a1 = count, a2 = flags, f12 = duration; role of the flags inferred) */
void anim_register_compressed_key_scheme(void);              /* 0x1d2f58: registers scheme 2 (24-byte keys); returns nothing (verified: game_init, whose next constant goes to v0) */

/* Batch 44 of the matching run: the compressed-key scheme's animation, as its stream callbacks and
 * anim_compressed_key_mul_recip see it. RenderWare's RtAnimAnimation, with the key array at +0x10. */
typedef struct CompressedKeyAnim {
    int scheme;                  /* +0x00 open (RenderWare's type id; not read by the stream callbacks) */
    int count;                   /* +0x04 number of keys (verified: stream_read, stream_write loop bound) */
    int flags;                   /* +0x08 open */
    float duration;              /* +0x0c open (RenderWare's duration; not read here) */
    CompressedKey *keys;         /* +0x10 the 0x18-byte keys (verified) */
} CompressedKeyAnim;
int anim_compressed_key_stream_size(CompressedKeyAnim *anim) AT_FN(0x1d2b38);    /* the scheme's stream-size callback: 22 bytes a key (no export entry; written in anim_compressed_key_mul_recip.c) */
/* The stream callbacks keep the key's previous-key pointer at +0x00 (CompressedKey.prev): on the stream it is an index. */
CompressedKeyAnim *anim_compressed_key_stream_read(void *stream, CompressedKeyAnim *anim);    /* 0x1d2b48: allocates and reads the keys, turning each previous-key index back into a pointer; the animation, or 0 on failure (verified shape) */
int anim_compressed_key_stream_write(CompressedKeyAnim *anim, void *stream);   /* 0x1d2cd8: writes the keys, previous-key pointers as indices; 1 on success, 0 on failure (result type inferred) */
/* The uncompressed key a loaded animation holds, which anim_compress_keys packs: 36 bytes, RenderWare's standard hierarchical-animation key (verified: stride and field offsets from its loads). */
typedef struct AnimSourceKey {
    struct AnimSourceKey *prev;  /* +0x00 the previous key of the same bone, or null (verified) */
    float time;                  /* +0x04 (verified) */
    float quat[4];               /* +0x08 rotation, x y z w (verified) */
    float trans[3];              /* +0x18 translation (verified) */
} AnimSourceKey;

#endif
