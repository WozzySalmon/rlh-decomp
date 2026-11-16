/* automap_clear_flag 0x165648: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since
 * automap_opened is declared AT_ABS (batch r447's proposal)).
 * Clears the automap's opened flag. */
#include "automap.h"

void automap_clear_flag(void)
{
    automap_opened = 0;
}
