/* mpeg_timestamp_queue_trim 0x1632f8: UNCHECKED (match_check.py: NO MATCH, 67 words differ, ours 90 words, original 91; same flow and operations, but the original rotates the loop with its header copied through temporaries (the record pointer in a1, length in t0 and the new record's length in a3 are copied from v0 at the loop bottom, and the stamps pointer is copied into s0 late), and ours allocates other registers).
 * Called under the ring's semaphore by mpeg_timestamp_queue_push with the record about to be queued: starting at the
 * oldest record (stamp_tail - stamp_head, modulo stamp_count), takes the bytes of the new record's range (position
 * field_10, length field_14) out of each record whose start lies inside it: the record's length shrinks and its
 * position moves forward (modulo the ring's size); a record left with no bytes is cleared (-1 stamps, position 0, if
 * it was in use) and stamp_head drops by one (not below 0). Stops at the first record that starts outside the range
 * or is empty. Returns 0 (verified: disassembly; the reading is inferred). */
#include "ipu.h"

int mpeg_timestamp_queue_trim(IpuRing *queue, IpuStamp *used)
{
    int more = 1;
    int count = queue->stamp_count;
    int index = (queue->stamp_tail - queue->stamp_head + count) % count;
    int size = queue->sector_count << 11;
    IpuStamp *stamps;
    IpuStamp *rec;
    int len;
    int used_len;
    int taken;
    int head;

    if (queue->stamp_head > 0) {
        stamps = queue->stamps;
        for (;;) {
            if (!more)
                break;
            rec = &stamps[index];
            len = rec->field_14;
            if (len == 0)
                break;
            used_len = used->field_14;
            if (used_len == 0)
                break;
            if ((rec->field_10 + size - used->field_10) % size < used_len) {
                taken = used->field_10 + used_len - rec->field_10;
                if (len < taken)
                    taken = len;
                len -= taken;
                rec->field_14 = len;
                rec->field_10 = (rec->field_10 + taken) % size;
                if (len == 0) {
                    if (rec->first >= 0) {
                        rec->field_14 = 0;
                        rec->first = -1;
                        rec->second = -1;
                        rec->field_10 = 0;
                    }
                    head = queue->stamp_head - 1;
                    queue->stamp_head = head >= 0 ? head : 0;
                }
            } else {
                more = 0;
            }
            index = (index + 1) % queue->stamp_count;
        }
    }
    return 0;
}
