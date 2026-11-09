/* swarm_message 0x144e28: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * The swarm member's message handler is vermin_message, called with its own arguments unchanged and the result dropped (verified from the disassembly: a call, not a tail jump; the return is int: it keeps the call from becoming a tail jump). */
#include "vermin.h"

int swarm_message(Actor *a, Actor *b, int c, void *d, void *e)
{
    int r = vermin_message(a, b, c, d, e);
    return r;
}
