/* mpeg_timestamp_queue_push 0x163468: byte for byte the original's (match_check.py: MATCH, 2026-11-09).
 * Under the ring's semaphore, if the timestamp queue (the IpuRing's stamps, a circular array: stamp_head counts the
 * records in use, stamp_tail is the next slot) has room: trims the consumed records (mpeg_timestamp_queue_trim), then
 * stores the record if either timestamp is valid (not negative) and counts it. Returns 1 if there was room, else 0
 * (verified: disassembly; roles of the fields inferred). */
#include "ipu.h"

int mpeg_timestamp_queue_push(IpuRing *queue, IpuStamp *stamp)
{
    int result = 0;

    WaitSema(queue->sema);
    if (queue->stamp_head < queue->stamp_count) {
        mpeg_timestamp_queue_trim(queue, stamp);
        if (stamp->first >= 0 || stamp->second >= 0) {
            queue->stamps[queue->stamp_tail].first = stamp->first;
            queue->stamps[queue->stamp_tail].second = stamp->second;
            queue->stamps[queue->stamp_tail].field_10 = stamp->field_10;
            queue->stamps[queue->stamp_tail].field_14 = stamp->field_14;
            queue->stamp_head++;
            queue->stamp_tail = (queue->stamp_tail + 1) % queue->stamp_count;
        }
        result = 1;
    }
    SignalSema(queue->sema);
    return result;
}
