/* stream.h: the sound stream's file-range read (stream_read_range_start
 * 0x1d9200, _request 0x1d92e0, _finish 0x1d9318, _wait 0x1d9380). Offsets
 * verified from stream_read_range_finish; roles inferred. */
#ifndef STREAM_H
#define STREAM_H
#include "rlh.h"

typedef struct StreamRead {
    char *buffer;                /* +0x00 the stream buffer the data lands in (verified: flushed from here) */
    int stream_index;            /* +0x04 the sound stream the read is on: sound_stream_open's result,
                                  * passed to sound_stream_wait, cleared when the read finishes; 0 none
                                  * (verified uses; stream_read_is_active tests it above 0) */
    int active;                  /* +0x08 a read is in flight (verified) */
    char unknown_0c[0x0c];       /* +0x0c..+0x17 nothing reads or writes them (verified: by name) */
    char file_name[0x80];        /* +0x18 the path of the file last searched on the disc: upper case, backslashes (inferred: stream_read_range_start compares with it, then copies into it) */
    int file_sector;             /* +0x98 that file's first disc sector (the disc search record starts here; inferred) */
    int file_bytes;              /* +0x9c that file's size in bytes (inferred) */
    char file_record_rest[0x1c]; /* +0xa0 the rest of the disc search record (unknown) */
    void (*done)(int arg1, int arg2);   /* +0xbc completion callback (verified) */
    int done_arg1;               /* +0xc0 its first argument; cleared after the call (verified) */
    int done_arg2;               /* +0xc4 its second argument (verified) */
} StreamRead;

extern StreamRead stream_read AT(0x3bcb28);
extern int stream_read_length AT(0x410750);   /* bytes the read covers (inferred from its use as the flush length) */

void SyncDCache(void *start, void *end);      /* library 0x2963d0 */
void stream_read_range_finish(void);   /* 0x1d9318 */
int stream_file_size_lookup(const char *name);   /* 0x1d93e0: looks the file up on the disc and returns its size (inferred from the CD search; the argument is passed on from level_data_read_to_buffer's first one) */
char *stream_read_range_request(const char *name, int offset, int size, void (*done)(int arg1, int arg2));   /* 0x1d92e0: starts a read of size bytes at offset; the 4th argument is stored as the completion callback at 0x3bcbe4 (stream_read.done; inferred); returns the buffer the data will land in (inferred: level_data_read_to_buffer copies from it after the wait) */
void stream_read_range_wait(void);   /* 0x1d9380: waits for the read to finish (verified: level_data_read_to_buffer ignores any result) */
void stream_file_path_build(char *path, const char *name);   /* 0x1d9170: makes the disc path of name in path: a backslash, name, ";1", upper case, every slash turned into a backslash (verified) */
char *stream_read_range_start(const char *name, unsigned int offset, unsigned int size);   /* 0x1d9200: finds the file (keeping its record), starts the sound stream's read of the sectors that hold the range into the stream buffer, and returns where offset's byte will be (verified) */
extern char stream_path_prefix[2] AT_ABS(0x410758);   /* "\\" (verified: its bytes): what stream_file_path_build starts a path with */
extern char stream_path_suffix[3] AT_ABS(0x410760);   /* ";1" (verified: its bytes): what it ends the name with */


/* Batch 44 of the matching run: the stream buffer (stream_buffer_init 0x1d9440, stream_buffer_size_for_level 0x1d94c8, stream_buffer_alloc_default 0x1d9538). */
extern int stream_buffer_per_level AT_ABS(0x365064);   /* nonzero: the buffer is sized per level (stream_buffer_size_for_level) and made in layer 1; stream_buffer_alloc_default does nothing when 0 (verified use; role inferred; the writers are open); the same word as MemState's +0x13c (mem.h) */
int stream_source_callback(void) AT_FN(0x1d9370);    /* the source stream_buffer_init gives the sound system: marks a read in flight (no export entry; written in stream_read_range_finish.c; its arguments are open) */
int stream_buffer_usable_size(void);               /* 0x1d95a0: the stream buffer's length less 6144 bytes (verified; role inferred) */
void stream_buffer_init(void);                      /* 0x1d9440: allocates the stream read buffer (stream_read.buffer) and installs stream_source_callback (verified) */

#endif
