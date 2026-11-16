/* movie_frame_queue_push 0x164018: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * With interrupts disabled (DIntr), marks the write slot's record ready (state 2), counts it and advances the
 * write index modulo the capacity; EIntr is tail-called (verified: disassembly). */
#include "movie_queue.h"

void movie_frame_queue_push(MovieFrameQueue *queue)
{
    DIntr();
    queue->records[queue->write_index].state = 2;
    queue->count++;
    queue->write_index = (queue->write_index + 1) % queue->capacity;
    EIntr();
}
