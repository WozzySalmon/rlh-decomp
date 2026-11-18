/* actor_fx_pipeline_save 0x1c2878: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Walks the clump's atomics with actor_fx_pipeline_save_cb and returns the pipeline word it found in the first atomic that has one (inferred; the buffer is not cleared first: verified from the words).
 * The export's range also holds actor_fx_pipeline_restore_cb at 0x1c28a0, written at the end of this file. */
#include "model.h"

void *actor_fx_pipeline_save(void *clump)
{
    void *found[2];

    RpClumpForAllAtomics(clump, actor_fx_pipeline_save_cb, found);
    return found[1];
}

/* actor_fx_pipeline_restore_cb 0x1c28a0 (no export entry: in actor_fx_pipeline_save's range): for an atomic
 * with geometry, stores the saved pipeline word in it; returns the atomic, so the walk goes on (verified from
 * the words). */
void *actor_fx_pipeline_restore_cb(void *atomic, void *word)
{
    RpAtomic *a = atomic;

    if (a->geometry)
        a->pipeline = word;
    return atomic;
}
