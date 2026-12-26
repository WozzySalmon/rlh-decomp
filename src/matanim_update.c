/* matanim_update 0x1517f8: Each tick clears a marker word, then runs the UV scroll update and the colour scroll
 * update. */
#include "matanim.h"

void matanim_update(void)
{
    matanim_update_marker = 0;
    matanim_uv_update();
    matanim_rgb_update();
}
