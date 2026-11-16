/* matanim_cmd_set_text_align 0x150868: byte for byte the original's (match_check.py: MATCH, 2026-11-12, adopted).
 * Matanim loader command: stores the value, as an integer, in the text overlay's align setting. */
#include "matanim.h"

void matanim_cmd_set_text_align(void *material, float value)
{
    if (material)
        matanim_text_align = (int)value;
}
