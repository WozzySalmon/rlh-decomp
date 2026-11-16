/* egg_sack_message 0x12f740: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the 0x72 query is a
 * switch on *data (two cases sharing one store and one return), and message 1's body starts with the pending
 * load).
 * Message 1 drops the pending sacks; 0x72 answers a query in *data: 0 asks whether
 * none are pending, 1 whether all are done (inferred).
 * The 0x72 query is a switch on *data, not an if/else chain: only that makes the two arms share the original's
 * one store and one return 1 (match_check.py MATCH). The case-1 body reads egg_sacks_pending before the test
 * because that is the original's order. */
#include "egg.h"

int egg_sack_message(Actor *sack, Actor *sender, int message, int *data)
{
    switch (message) {
    case MSG_START:
        if (egg_sacks_pending > 0)
            egg_sacks_drop();
        return 1;
    case MSG_QUERY_STATE:
        switch (*data) {
        case 0:
            *data = (egg_sacks_pending == 0);
            break;
        case 1:
            *data = egg_sacks_done();
            break;
        default:
            return 0;
        }
        return 1;
    default:
        return 0;
    }
}
