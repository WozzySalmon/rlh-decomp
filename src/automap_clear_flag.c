/* automap_clear_flag 0x165648: clears the automap's opened flag. */
#include "automap.h"

void automap_clear_flag(void)
{
    automap_opened = 0;
}
