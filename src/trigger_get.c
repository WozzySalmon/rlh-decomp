/* trigger_get 0x192fd0: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Trigger flag n (0 always set, 255 never). */
#include "trigger.h"

int trigger_get(int n)
{
    if (n == TRIGGER_ALWAYS)
        return 1;
    if (n == TRIGGER_NEVER)
        return 0;
    return trigger_flags[n];
}
