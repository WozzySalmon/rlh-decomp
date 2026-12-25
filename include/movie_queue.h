/* movie_queue.h: the movie player's decoded-frame queue and small helpers
 * (0x163e20-0x164168). Offsets from the disassembly (verified); meanings
 * inferred from the port's notes. Labels: verified, inferred, open. */
#ifndef MOVIE_QUEUE_H
#define MOVIE_QUEUE_H
#include "rlh.h"

/* A frame record, 0x4ce40 bytes each: a state word and the two GIF packet buffers the decode loop builds the
 * frame's packets in. */
typedef struct MovieFrameRecord {
    int state;                            /* +0x00 0 empty (movie_frame_queue_init), 2 ready (movie_frame_queue_push) (verified) */
    char pad_04[0x3c];                 /* +0x04 brings the packets to a 64-byte boundary (inferred) */
    char top_field_packet[0x26700];    /* +0x40 the top field's GIF packet: the frame's texture upload plus
                                        * its sprite (verified: movie_vsync_handler sends it for that field and
                                        * movie_decode_loop builds it with whole_frame 0) */
    char bottom_field_packet[0x26700]; /* +0x26740 the bottom field's: the sprite alone (verified: the send
                                        * and the whole_frame 1 call). Each buffer is the space between those
                                        * offsets that the record's 0x4ce40 leaves (inferred) */
} MovieFrameRecord;

/* The ring of decoded frames: record slots and image buffers, 0x14 bytes. */
typedef struct MovieFrameQueue {
    char *images;                /* +0x00 image buffers, 0x195000 bytes each (verified) */
    MovieFrameRecord *records;   /* +0x04 (verified) */
    volatile int write_index;             /* +0x08 next slot to fill (verified) */
    volatile int count;                   /* +0x0c slots filled (verified) */
    int capacity;                /* +0x10 (verified) */
} MovieFrameQueue;

/* A timestamp record popped from the MPEG library's queue: 32 bytes, of which the callback keeps the first two 8-byte words (inferred: the callback's frame reserves 32 bytes for it; the rest is open). */
typedef struct MovieTimestamp {
    long long first;
    long long second;
    long long unknown_10[2];     /* +0x10 nothing writes or reads them (verified: mpeg_timestamp_queue_pop, movie_mpeg_timestamp_callback) */
} MovieTimestamp;

/* The picture record the MPEG library hands the callback; only +8..+0x18 is written here. */
typedef struct MoviePicture {
    int type;                    /* +0x00 sceMpegCbData.type (inferred: Sony's layout) */
    char pad_04[0x04];
    long long timestamp[2];      /* +0x08 the popped record's first two words (verified) */
} MoviePicture;

extern MovieFrameQueue movie_frame_queue AT(0x2dbb30);   /* the movie's decoded-frame queue (verified: the address the handlers pass to the queue calls) */
extern char mpeg_timestamp_queue[] AT(0x2dbf08);   /* the MPEG timestamp queue (open: layout) */
int mpeg_timestamp_queue_pop(void *queue, MovieTimestamp *out);   /* 0x163558: nonzero result unused here (open) */
int DIntr(void);    /* 0x29a7c8: returns the previous interrupt state (Sony's libkernel; declared void, fx_mat_bridge's code differs) */
int EIntr(void);    /* 0x29a810: returns the previous interrupt state (Sony's libkernel) */

int movie_mpeg_timestamp_callback(void *mpeg, MoviePicture *picture);   /* 0x163e20 */
int ring_copy_wrapped_spans(char *dst1, int len1, char *dst2, int total, char *src1, int off, char *src2, int len2);   /* 0x163e68 (parameters inferred) */
void movie_frame_queue_init(MovieFrameQueue *queue, char *images, MovieFrameRecord *records, int capacity);   /* 0x163fa0 */
void movie_shutdown_hook_noop(void);   /* 0x163fe8 */
void movie_frame_queue_reset(MovieFrameQueue *queue);   /* 0x163ff0 */
int movie_frame_queue_is_full(MovieFrameQueue *queue);   /* 0x164000 */
void movie_frame_queue_push(MovieFrameQueue *queue);   /* 0x164018 */
char *movie_frame_queue_get_write_slot(MovieFrameQueue *queue);   /* 0x164088 */
int movie_frame_queue_is_empty(MovieFrameQueue *queue);   /* 0x1640d0 */
MovieFrameRecord *movie_frame_queue_get_read_slot(MovieFrameQueue *queue);   /* 0x1640e0 */
void movie_frame_queue_pop(MovieFrameQueue *queue);   /* 0x164148 */

#endif
