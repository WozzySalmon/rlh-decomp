/* bolt_advance_timer 0x185f60: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Adds a time step to a bolt's age. */
#include "bolt.h"

void bolt_advance_timer(Bolt *bolt, float step)
{
    bolt->age = bolt->age + step;
}
