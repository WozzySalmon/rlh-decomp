/* anim_register_compressed_key_scheme 0x1d2f58: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Registers keyframe scheme 2 (24-byte keys) with RenderWare: fills a table of the scheme's id, key size and eight
 * callbacks (key to matrix, blend, interpolate, add, multiply by reciprocal, stream read, write and size) and
 * hands it to RtAnimRegisterInterpolationScheme, returning its result (verified from the words; the callbacks'
 * roles are inferred from RenderWare's table order). */
#include "animkey.h"

typedef struct CompressedKeyScheme {   /* the table on the stack: RenderWare's RtAnimInterpolatorInfo (inferred) */
    int id;                      /* +0x00 2 (verified) */
    int key_size;                /* +0x04 24 (verified) */
    void *to_matrix;             /* +0x08 */
    void *blend;                 /* +0x0c */
    void *interpolate;           /* +0x10 */
    void *add;                   /* +0x14 */
    void *mul_recip;             /* +0x18 */
    void *stream_read;           /* +0x1c */
    void *stream_write;          /* +0x20 */
    void *stream_size;           /* +0x24 */
} CompressedKeyScheme;

int anim_register_compressed_key_scheme(void)
{
    CompressedKeyScheme scheme;

    scheme.id = 2;
    scheme.key_size = 24;
    scheme.to_matrix = (void *)anim_compressed_key_to_matrix;
    scheme.blend = (void *)anim_compressed_key_blend;
    scheme.interpolate = (void *)anim_compressed_key_interpolate;
    scheme.add = (void *)anim_compressed_key_add;
    scheme.mul_recip = (void *)anim_compressed_key_mul_recip;
    scheme.stream_read = (void *)anim_compressed_key_stream_read;
    scheme.stream_write = (void *)anim_compressed_key_stream_write;
    scheme.stream_size = (void *)anim_compressed_key_stream_size;
    return RtAnimRegisterInterpolationScheme(&scheme);
}
