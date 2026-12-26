/* matanim_cmd_set_text_colour 0x150880: Matanim loader command: stores the value, as an integer, in the text overlay's
 * colour setting. */
#include "matanim.h"

void matanim_cmd_set_text_colour(void *material, float value)
{
    if (material)
        matanim_text_colour = (int)value;
}
