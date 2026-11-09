/* hive_message 0x12fd10: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * The hive's message handler (verified: disassembly): message 0x49 lowers the counter at data +0x4c and 0x62 the one at
 * data +0x48 (each only when above 0); both answer 1, any other message 0. The counters' meaning is open (hive_update
 * counts attackers sent at +0x4c and swarms released at +0x48; inferred, so these undo one). */
#include "gameplay.h"

int hive_message(Actor *actor, Actor *sender, int message, void *data, void *reply)
{
    char *d = (char *)actor + 0x168;

    switch (message) {
    case 0x49:
        if (*(int *)(d + 0x4c) > 0)
            (*(int *)(d + 0x4c))--;
        return 1;
    case 0x62:
        if (*(int *)(d + 0x48) > 0)
            (*(int *)(d + 0x48))--;
        return 1;
    }
    return 0;
}
