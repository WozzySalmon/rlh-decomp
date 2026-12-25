/* ring_buffer.h: the movie player's byte rings (0x1cf900-0x1cfc14) and the MPEG put function that fills the audio
 * one. Offsets from the disassembly (verified); names and roles inferred. Labels: verified, inferred, open. */
#ifndef RING_BUFFER_H
#define RING_BUFFER_H
#include "rlh.h"
#include "movie_audio.h"

/* A ring of 0x50000 bytes with its bookkeeping after the data (ring_buffer_init stores the size 0x50000). */
typedef struct RingBuffer {
    char data[0x50000];          /* +0x00000 the bytes (verified) */
    int write_pos;               /* +0x50000 where the next byte goes, modulo size (verified: ring_buffer_commit) */
    int used;                    /* +0x50004 bytes stored and not yet consumed (verified) */
    int size;                    /* +0x50008 0x50000 (verified: ring_buffer_init) */
} RingBuffer;

/* What the MPEG library hands a put function (the layout of the PS2 SDK's sceMpegCbDataStr; verified use: +8 and
 * +0xc, and movie_video_put's two 64-bit reads at +0x10 and +0x18). */
typedef struct MovieChunk {
    int type;                    /* +0x00 sceMpegCbDataStr.type (inferred: Sony's layout) */
    unsigned char *header;       /* +0x04 sceMpegCbDataStr.header (inferred) */
    char *data;                  /* +0x08 the bytes to store (verified) */
    int size;                    /* +0x0c how many (verified) */
    long long pts;               /* +0x10 64-bit; movie_video_put hands it to movie_timestamp_push first (verified read; the SDK's pts, inferred) */
    long long dts;               /* +0x18 64-bit; handed on second (verified read; the SDK's dts, inferred) */
} MovieChunk;

extern MovieAudio movie_audio_stream AT(0x2dbf78);   /* the movie soundtrack's stream record (verified: the first argument of movie_ring_write's calls to the movie_audio_ring_* functions) */

int movie_ring_write(void *mpeg, MovieChunk *chunk, RingBuffer *ring);   /* 0x1cf900: an MPEG put function (inferred): copies the chunk's bytes (up to the ring's end, then the rest from its start) into the audio stream's free spans and commits them; true if any were written (verified from the words; the first argument is unused) */
int ring_buffer_copy_wrapped(char *dst1, int len1, char *dst2, int total, char *src1, int off, char *src2, int len2);   /* 0x1cf9d8: the same copy as ring_copy_wrapped_spans (0x163e68) */
void ring_buffer_init(RingBuffer *ring);   /* 0x1cfb10 */
void movie_shutdown_hook(void);   /* 0x1cfb28: does nothing */
int ring_buffer_write_span(RingBuffer *ring, char **out);   /* 0x1cfb30: the free bytes after the write position as one span: sets *out and returns the free count; 0 and *out untouched when full (verified: no wrap handling) */
void ring_buffer_commit(RingBuffer *ring, int count);   /* 0x1cfb60: counts up to `count` bytes (no more than are free) as written */
int ring_buffer_read_span(RingBuffer *ring, char **out);   /* 0x1cfba8: the stored bytes as one span starting at the read position (write_pos - used, modulo size): sets *out and returns the stored count; 0 when empty (verified) */
int ring_buffer_consume(RingBuffer *ring, int count);   /* 0x1cfbf0: counts up to `count` stored bytes as read; returns how many (verified 2026-11-21: the original leaves the count in v0; the one caller ignores it) */

#endif
