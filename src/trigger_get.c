/* trigger_get 0x192fd0: trigger flag n (0 always set, 255 never). */
#include "trigger.h"

int trigger_get(int n)
{
    if (n == TRIGGER_ALWAYS)
        return 1;
    if (n == TRIGGER_NEVER)
        return 0;
    return trigger_flags[n];
}
