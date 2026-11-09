/* bolts_init_pool 0x185f70: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Shuts the pool down; with count > 0 builds the pipeline (failing with 0 if it can't), allocates count 0x90-byte records, stores the array and count, free list = the first record, active list empty, generation 0, then links records 0 to count-2 through their next (+0x88) with generation (+0x80) 0 and the previous-link (+0x84) 0, the last linked record's next 0; returns 0 on success and 1 on failure (no pipeline, no memory, or count <= 0) (verified: the last record is never initialised, so the pool holds count-1 usable records). */
#include "bolt.h"
#include "mem.h"

int bolts_init_pool(int count)
{
    Bolt *records;
    int i;

    bolts_shutdown();
    if (count > 0) {
        if (bolt_pipeline_build() != 1)
            return 1;
        records = mem_alloc_tracked(count * 0x90);
        bolt_pool.records = records;
        if (records == 0)
            return 1;
        bolt_pool.count = count;
        bolt_pool.generation = 0;
        bolt_pool.active = 0;
        bolt_pool.free = records;
        records[0].prev_link = 0;
        records[0].generation = 0;
        for (i = 1; i < count - 1; i++) {
            records[i - 1].next = &records[i];
            records[i].prev_link = 0;
            records[i].generation = 0;
        }
        records[i - 1].next = 0;
        return 0;
    }
    return 1;
}
