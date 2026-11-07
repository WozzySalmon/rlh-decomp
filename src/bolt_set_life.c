/* bolt_set_life: stores life of a live bolt (nothing for a dead handle). */
#include "bolt.h"

void bolt_set_life(int handle, float value)
{
    Bolt *bolt = bolt_ptr_from_handle(handle);

    if (bolt != 0)
        bolt->life = value;
}
