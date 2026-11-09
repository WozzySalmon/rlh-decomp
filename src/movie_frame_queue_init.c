/* movie_frame_queue_init 0x163fa0: UNCHECKED (match_check.py: NO MATCH, 2 words differ, ours 18 words, original 18; the stores to +0x04 (records) and +0x08 (write_index) come out in the other order; the loop address is built per iteration with a multiply as the original's, which needed the cast form below). Sets up the frame queue (image buffers, record slots, capacity), empties it and marks every record's state 0 (verified: disassembly). */
#include "movie_queue.h"

void movie_frame_queue_init(MovieFrameQueue *queue, char *images, MovieFrameRecord *records, int capacity)
{
    int i;

    queue->count = 0;
    queue->images = images;
    queue->write_index = 0;
    queue->capacity = capacity;
    queue->records = records;
    for (i = 0; i < capacity; i++) {
        MovieFrameRecord *record = (MovieFrameRecord *)((char *)queue->records + i * sizeof(MovieFrameRecord));
        record->state = 0;
    }
}
