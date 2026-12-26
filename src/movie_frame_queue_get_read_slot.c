/* movie_frame_queue_get_read_slot 0x1640e0: The oldest queued record, (write_index - count + capacity) % capacity, or
 * 0 when the queue is empty (verified). */
#include "movie_queue.h"

MovieFrameRecord *movie_frame_queue_get_read_slot(MovieFrameQueue *queue)
{
    return movie_frame_queue_is_empty(queue) ? 0 : &queue->records[(queue->write_index - queue->count + queue->capacity) % queue->capacity];
}
