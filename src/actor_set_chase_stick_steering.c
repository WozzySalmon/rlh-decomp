/* actor_set_chase_stick_steering 0x194c48: Stores the flag the chase run reads to let the stick steer across a spline
 * camera's frame (inferred). */
#include "path.h"

void actor_set_chase_stick_steering(int on)
{
    chase_stick_steering = on;
}
