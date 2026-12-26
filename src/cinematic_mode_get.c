/* cinematic_mode_get 0x1d0960: The cinematic mode (0 off, 1 on, 2 ending). */
#include "screenfx.h"

int cinematic_mode_get(void)
{
    return cinematic_mode;
}
