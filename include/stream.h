/* stream.h: the sound stream's file-range read (stream_read_range_start
 * 0x1d9200, _request 0x1d92e0, _finish 0x1d9318, _wait 0x1d9380). Offsets
 * verified from stream_read_range_finish; roles inferred. */
#ifndef STREAM_H
#define STREAM_H
#include "rlh.h"

typedef struct StreamRead {
    char *buffer;                /* +0x00 the stream buffer the data lands in (verified: flushed from here) */
    int unknown_04;              /* +0x04 cleared when the read finishes (open) */
    int active;                  /* +0x08 a read is in flight (verified) */
    char unknown_0c[0xb0];
    void (*done)(int arg1, int arg2);   /* +0xbc completion callback (verified) */
    int done_arg1;               /* +0xc0 its first argument; cleared after the call (verified) */
    int done_arg2;               /* +0xc4 its second argument (verified) */
} StreamRead;

extern StreamRead stream_read AT(0x3bcb28);
extern int stream_read_length AT(0x410750);   /* bytes the read covers (inferred from its use as the flush length) */

void SyncDCache(void *start, void *end);      /* library 0x2963d0 */
void stream_read_range_finish(void);          /* 0x1d9318 */

#endif
