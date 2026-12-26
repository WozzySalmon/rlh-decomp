/* bolt_set_half_width: Stores half_width of a live bolt (nothing for a dead handle). */
#include "bolt.h"

void bolt_set_half_width(int handle, float value)
{
    Bolt *bolt = bolt_ptr_from_handle(handle);

    if (bolt != 0)
        bolt->half_width = value;
}
