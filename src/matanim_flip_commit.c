/* matanim_flip_commit 0x150ab8: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Copies the flip entry being built into the section's table when the material is set and the entry has frames,
 * then clears the builder. */
#include "matanim.h"
#include "system.h"

void matanim_flip_commit(void *material, int section)
{
    if (material && matanim_flip_builder.count)
        matanim_flip_add(&matanim_flip_builder, section);
    memset(&matanim_flip_builder, 0, sizeof(MatanimFlip));
}
