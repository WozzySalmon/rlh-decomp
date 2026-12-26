/* rand_angle 0x1cf758: A random angle, 0 to 2047 (a full turn is 2048). */
#include "rand.h"
#include "system.h"

int rand_angle(void)
{
    return rand() & 0x7ff;
}
