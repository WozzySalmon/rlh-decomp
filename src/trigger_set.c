/* trigger_set 0x193000: sets trigger flag n to 0 or 1 and says so on the
 * debug console; 0 and 255 can't be written. */
#include "trigger.h"
#include "system.h"

void trigger_set(int n, int value)
{
    if (n == TRIGGER_ALWAYS || n == TRIGGER_NEVER)
        return;
    value = value != 0;
    trigger_flags[n] = value;
    debug_printf("Trigger #%d set to %d.\n", n, value);
}
