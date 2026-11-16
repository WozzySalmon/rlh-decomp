/* trigger_set 0x193000: byte for byte the original's (match_check.py: MATCH, 2026-11-15, since the clamp to 0 or 1
 * is written as an if (value != 0) value = 1, which the compiler turns into the original's movz instead of sltu).
 * Sets trigger flag n to 0 or 1 and says so on the
 * debug console; 0 and 255 can't be written. */
#include "trigger.h"
#include "system.h"

void trigger_set(int n, int value)
{
    if (n == TRIGGER_ALWAYS || n == TRIGGER_NEVER)
        return;
    if (value != 0)
        value = 1;
    trigger_flags[n] = value;
    debug_printf("Trigger #%d set to %d.\n", n, value);
}
