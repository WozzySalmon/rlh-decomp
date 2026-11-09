/* actor_fx_pipeline_restore 0x1c28b8: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Stores a pipeline word saved by actor_fx_pipeline_save in every atomic of the clump that has geometry (actor_fx_pipeline_restore_cb; verified from the words). */
#include "model.h"

void actor_fx_pipeline_restore(void *clump, void *word)
{
    RpClumpForAllAtomics(clump, actor_fx_pipeline_restore_cb, word);
}
