/* movie_frame_queue_reset 0x163ff0: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Zeroes the queue's count and write index (verified). */
#include "movie_queue.h"

void movie_frame_queue_reset(MovieFrameQueue *queue)
{
    queue->count = 0;
    queue->write_index = 0;
}
