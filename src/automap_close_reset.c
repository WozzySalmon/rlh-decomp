/* automap_close_reset 0x16a420: closing the automap page clears its
 * opened flag (verified). */
#include "screen.h"

void automap_close_reset(void)
{
    automap_clear_flag();
}
