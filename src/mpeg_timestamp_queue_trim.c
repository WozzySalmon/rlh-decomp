/* mpeg_timestamp_queue_trim 0x1632f8: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the
 * range test's modulo is a static inline helper (ring_mod): its divide-by-zero check compares with zero, not the
 * loop's hoisted 0 register).
 * Called under the ring's semaphore by mpeg_timestamp_queue_push with the record about to be queued: starting at the
 * oldest record (stamp_tail - stamp_head, modulo stamp_count), takes the bytes of the new record's range (position
 * field_10, length field_14) out of each record whose start lies inside it: the record's length shrinks and its
 * position moves forward (modulo the ring's size); a record left with no bytes is cleared (-1 stamps, position 0, if
 * it was in use) and stamp_head drops by one (not below 0). Stops at the first record that starts outside the range
 * or is empty. Returns 0 (verified: disassembly; the reading is inferred). */
#include "ipu.h"

/* The range test's modulo is a small inline helper in the original: its divide-by-zero check then compares with
 * $zero, not with the loop's hoisted 0 register (inferred; found by match_check). */
static inline int ring_mod(int a, int n)
{
    return a % n;
}

int mpeg_timestamp_queue_trim(IpuRing *queue, IpuStamp *used)
{
    int more = 1;
    int count = queue->stamp_count;
    int index = (queue->stamp_tail - queue->stamp_head + count) % count;
    int size = queue->sector_count << 11;
    IpuStamp *rec;
    int taken;
    int head;

    if (queue->stamp_head > 0) {
        while (more) {
            rec = &queue->stamps[index];
            if (rec->field_14 == 0)
                break;
            if (used->field_14 == 0)
                break;
            if (ring_mod(rec->field_10 + size - used->field_10, size) < used->field_14) {
                taken = used->field_10 + used->field_14 - rec->field_10;
                if (rec->field_14 < taken)
                    taken = rec->field_14;
                rec->field_10 = (rec->field_10 + taken) % size;
                rec->field_14 = rec->field_14 - taken;
                if (rec->field_14 == 0) {
                    if (rec->first >= 0) {
                        rec->first = -1;
                        rec->second = -1;
                        rec->field_10 = 0;
                        rec->field_14 = 0;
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
