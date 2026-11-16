/* movie_frame_queue_get_write_slot 0x164088: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * The image buffer (0x195000 bytes each) at the write index, or 0 when the queue is full (verified). */
#include "movie_queue.h"

char *movie_frame_queue_get_write_slot(MovieFrameQueue *queue)
{
    return movie_frame_queue_is_full(queue) ? 0 : queue->images + queue->write_index * 0x195000;
}
