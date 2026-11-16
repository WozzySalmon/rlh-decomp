/* matanim_cmd_set_text_option_byte 0x150768: byte for byte the original's (match_check.py: MATCH, 2026-11-10,
 * adopted).
 * Matanim loader command: stores the value as a byte in the flip entry being built (its state byte, +0x50). */
#include "matanim.h"

void matanim_cmd_set_text_option_byte(void *material, float value)
{
    if (material)
        matanim_flip_builder.state = (int)value;
}
