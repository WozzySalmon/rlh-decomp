/* matanim_cmd_set_text_x 0x150838: Matanim loader command: stores the value, as an integer, in the text overlay's x
 * setting. */
#include "matanim.h"

void matanim_cmd_set_text_x(void *material, float value)
{
    if (material)
        matanim_text_x = (int)value;
}
