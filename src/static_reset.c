/* static_reset 0x1ba088: Clears the 28-byte screen static state at 0x364d60 (verified: memset(0x364d60, 0, 28)). */
#include "screenfx.h"
#include "system.h"

void static_reset(void)
{
    memset(&screen_static, 0, sizeof(ScreenStatic));
}
