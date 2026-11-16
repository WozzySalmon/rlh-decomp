/* movie_frame_queue_init 0x163fa0: byte for byte the original's (match_check.py: MATCH, 2026-11-09 ).
 * Sets up the frame queue (image buffers, record slots, capacity), empties it and marks every record's state 0
 * (verified: disassembly). The store order below is the one that gives the original's: in source records,
 * capacity, then the volatile write_index, the scheduler emits count, images, i = 0, write_index, records, and the
 * capacity store in the blez's delay slot; the loop address is built per iteration with a multiply as the
 * original's, which needed the cast form. */
#include "movie_queue.h"

void movie_frame_queue_init(MovieFrameQueue *queue, char *images, MovieFrameRecord *records, int capacity)
{
    int i;

    queue->count = 0;
    queue->images = images;
    queue->records = records;
    queue->capacity = capacity;
    queue->write_index = 0;
    for (i = 0; i < capacity; i++) {
        MovieFrameRecord *record = (MovieFrameRecord *)((char *)queue->records + i * sizeof(MovieFrameRecord));
        record->state = 0;
    }
}
