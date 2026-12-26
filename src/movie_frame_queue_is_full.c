/* movie_frame_queue_is_full 0x164000: 1 when the count equals the capacity (verified). */
#include "movie_queue.h"

int movie_frame_queue_is_full(MovieFrameQueue *queue)
{
    return queue->count == queue->capacity;
}
