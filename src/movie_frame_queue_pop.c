/* movie_frame_queue_pop 0x164148: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Decrements the count when it is above zero (verified). */
#include "movie_queue.h"

void movie_frame_queue_pop(MovieFrameQueue *queue)
{
    if (queue->count > 0)
        queue->count--;
}
