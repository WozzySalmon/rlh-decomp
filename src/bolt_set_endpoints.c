/* bolt_set_endpoints 0x185d98: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Copies a bolt's start and end points. */
#include "bolt.h"

void bolt_set_endpoints(int handle, RwV3d *start, RwV3d *end)
{
    Bolt *bolt = bolt_ptr_from_handle(handle);

    if (bolt != 0) {
        bolt->start = *start;
        bolt->end = *end;
    }
}
