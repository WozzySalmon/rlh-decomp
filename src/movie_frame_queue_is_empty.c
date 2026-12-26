/* movie_frame_queue_is_empty 0x1640d0: 1 when the count is zero (verified). */
#include "movie_queue.h"

int movie_frame_queue_is_empty(MovieFrameQueue *queue)
{
    return queue->count == 0;
}
