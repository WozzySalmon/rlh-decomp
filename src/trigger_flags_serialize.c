/* trigger_flags_serialize 0x193048: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the two
 * loops are one if/else with one return, and debug_printf gets the flag).
 * Saves (mode bit 0 set) the 256
 * trigger flags to a 32-byte bit array, one bit each, or loads them back
 * through trigger_set. Returns the 32 bytes used. */
#include "trigger.h"
#include "system.h"

int trigger_flags_serialize(int mode, unsigned char *buffer)
{
    unsigned int i;

    if (mode & 1) {
        for (i = 0; i < 256; i++) {
            int flag = trigger_get(i);

            if ((i & 7) == 0)
                buffer[i >> 3] = 0;
            if (flag)
                buffer[i >> 3] |= 1 << (i & 7);
            debug_printf("Trigger #%d set to %d.\n", i, flag);
        }
    } else {
        for (i = 0; i < 256; i++)
            trigger_set(i, buffer[i >> 3] & (1 << (i & 7)));
    }
    return 0x20;
}
