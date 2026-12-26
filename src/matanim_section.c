/* matanim_section 0x151210: Loads the material animations of one level section when the level has data for it. */
#include "matanim.h"

void matanim_section(int section)
{
    char *data = level_matanim->data[section];

    if (data)
        matanim_load(data, section);
}
