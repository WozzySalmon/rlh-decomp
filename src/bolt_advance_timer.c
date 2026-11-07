/* bolt_advance_timer 0x185f60: adds a time step to a bolt's age. */
#include "bolt.h"

void bolt_advance_timer(Bolt *bolt, float step)
{
    bolt->age = bolt->age + step;
}
