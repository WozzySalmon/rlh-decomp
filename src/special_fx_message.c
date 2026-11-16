/* special_fx_message 0x1d4920: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * The special-fx actor's message handler: ignores everything and returns 1 (verified from the words). */
#include "special_fx.h"

int special_fx_message(Actor *actor, Actor *sender, int message, int *data, int data2)
{
    return 1;
}
