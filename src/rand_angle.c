/* rand_angle 0x1cf758: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * A random angle, 0 to 2047 (a full turn is 2048). */
#include "rand.h"
#include "system.h"

int rand_angle(void)
{
    return rand() & 0x7ff;
}
