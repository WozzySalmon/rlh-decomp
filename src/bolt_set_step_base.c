/* bolt_set_step_base: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Stores step_base of a live bolt (nothing for a dead handle). */
#include "bolt.h"

void bolt_set_step_base(int handle, float value)
{
    Bolt *bolt = bolt_ptr_from_handle(handle);

    if (bolt != 0)
        bolt->step_base = value;
}
