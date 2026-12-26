/* matanim_cmd_set_text_word 0x150788: Matanim loader command: stores the float in the flip entry being built (its
 * period, +0x48). */
#include "matanim.h"

void matanim_cmd_set_text_word(void *material, float value)
{
    if (material)
        matanim_flip_builder.period = value;
}
