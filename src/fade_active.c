/* fade_active 0x16ec20: nonzero while the tint's frame count has not run out (verified). */
#include "screen.h"

int fade_active(void)
{
    return screen_tint.frames_left != 0;
}
