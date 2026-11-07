/* bolt_set_shape: stores shape of a live bolt (nothing for a dead handle). */
#include "bolt.h"

void bolt_set_shape(int handle, float value)
{
    Bolt *bolt = bolt_ptr_from_handle(handle);

    if (bolt != 0)
        bolt->shape = value;
}
