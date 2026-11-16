/* screen09_cb7 0x16a418: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * A jump stub into the automap teardown routine, automap_free_room_buffers (verified from the words). */
#include "automap.h"

void screen09_cb7(void)
{
    automap_free_room_buffers();
}
