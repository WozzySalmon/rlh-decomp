/* bolt_set_core_colour: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Copies 4 colour bytes into a live bolt (nothing for a dead handle). */
#include "bolt.h"

void bolt_set_core_colour(int handle, BoltColour *colour)
{
    Bolt *bolt = bolt_ptr_from_handle(handle);

    if (bolt != 0)
        bolt->core_colour = *colour;
}
