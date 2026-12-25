/* movie_audio.h: the movie soundtrack's stream record and its ring buffer (0x1565xx-0x156bxx). */
#ifndef MOVIE_AUDIO_H
#define MOVIE_AUDIO_H
#include "rlh.h"

/* The movie audio stream record (named stream_thread_* and movie_audio_* by the export), 0x5c bytes seen.
 * The ring buffer is the IOP heap buffer at buffer_base, size bytes. */
typedef struct MovieAudio {
    int state;           /* +0x00 0 closed, 1 prefix full (set by commit_write), 2 playing (movie_audio_start), 3 stopped (verified) */
    char prefix[40];     /* +0x04 a small linear buffer the first 40 bytes are written to before the ring (inferred: ring_get_free_spans) */
    unsigned int prefix_fill;     /* +0x2c bytes of prefix written (verified) */
    int ring_data;       /* +0x30 the ring's source buffer address, set by stream_thread_init's a1 (inferred) */
    int write_pos;       /* +0x34 write position in the ring (verified) */
    int bytes_written;   /* +0x38 running total written (inferred) */
    int ring_size;       /* +0x3c ring size, stream_thread_init's a2 (inferred) */
    int bytes_total;     /* +0x40 second running total (inferred) */
    int buffer_base;     /* +0x44 the IOP heap buffer (sceSifAllocIopHeap result; verified) */
    int size;            /* +0x48 its size, stream_thread_init's a3 (verified) */
    int read_pos;      /* +0x4c read position in the IOP buffer, advanced modulo size by pump_to_iop (verified) */
    int buffer_offset;   /* +0x50 the playback position movie_audio_stop reads from the SPU, in the buffer (verified) */
    int bytes_sent;      /* +0x54 bytes copied to the IOP buffer since init; the buffer is full once it reaches size
                          * (verified: pump_to_iop, ring_is_full) */
    int control_block;   /* +0x58 the IOP heap 0x800-byte control block (verified) */
} MovieAudio;

void spu_set_input_volume(int volume);   /* 0x156d60 */
int sceSdRemote(int a, long b, ...);   /* 0x2819e0 */
int sceSifAllocIopHeap(int size);   /* 0x29a028 */
int sceSifFreeIopHeap(int address);   /* 0x29a110 */
int sif_dma_copy_wait(int iop_address, void *ee_address, int size);   /* 0x156c80: returns size, 0 when there is nothing to copy (verified) */

/* Sony's SIF DMA transfer record (SifDmaTransfer_t): 16 bytes (verified: sif_dma_copy_wait's stores). */
typedef struct SifDmaTransfer {
    void *src;      /* +0x00 source address (verified: the EE buffer) */
    int dest;       /* +0x04 destination address (verified: the IOP address) */
    int size;       /* +0x08 bytes (verified) */
    int attr;       /* +0x0c attributes, 0 (verified) */
} SifDmaTransfer;
int sceSifSetDma(SifDmaTransfer *transfer, int count);   /* 0x295f10: Sony's; named in the export; returns a transfer id */
int sceSifDmaStat(int id);   /* 0x295f00: Sony's; named in the export; negative when the transfer has finished (verified: the wait loop) */
extern char movie_audio_control_image[0x800] AT(0x4147c0);   /* the control block's image, zeroed and copied to the IOP (verified) */

int stream_thread_init(MovieAudio *m, int a1, int a2, int a3);   /* 0x156568 */
int stream_thread_free(MovieAudio *m);   /* 0x156610 */
void movie_audio_stop(MovieAudio *m);   /* 0x156648 */
void movie_audio_start(MovieAudio *m);   /* 0x1566c8 */
void movie_audio_start_jump(MovieAudio *m);   /* 0x156738 */
void movie_audio_close(MovieAudio *m);   /* 0x156740 */
void movie_audio_ring_get_free_spans(MovieAudio *m, int *p1, int *n1, int *p2, int *n2);   /* 0x156788 */
void movie_audio_ring_commit_write(MovieAudio *m, unsigned int count);   /* 0x156828 */
int movie_audio_ring_is_full(MovieAudio *m);   /* 0x1568a8 */
int movie_audio_pump_to_iop(MovieAudio *m);   /* 0x1568c0 */
int movie_audio_copy_spans_to_iop(int p1, int n1, int p2, int n2, int src1, int src1_len, int src2, int src2_len);   /* 0x156b20: copies the ring (src1 then src2) to the IOP spans p1, p2; returns the bytes copied (inferred); the last four arguments are in t0-t3 */
void movie_audio_ring_read_spans(int *p1, int *n1, int *p2, int *n2, MovieAudio *m, int position);   /* 0x156a78 */

#endif
