/* matanim_cmd_set_text_y 0x150850: Matanim loader command: stores the value, as an integer, in the text overlay's y
 * setting. */
#include "matanim.h"

void matanim_cmd_set_text_y(void *material, float value)
{
    if (material)
        matanim_text_y = (int)value;
}
