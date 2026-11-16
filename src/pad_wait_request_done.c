/* pad_wait_request_done 0x1ab738: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the wait
 * is a do-while on a done flag with a 'still waiting' continue arm: that shape makes GCC if-convert both state
 * tests into movn/movz).
 * Polls the port's pad request until it completes (1) or fails (0) (verified: request state 0 is complete, 1
 * failed, anything else keeps waiting). */
#include "input.h"

int pad_wait_request_done(int port)
{
    int done = 0;
    int r;

    do {
        r = scePadGetReqState(port, 0);
        if (r == 1)
            return 0;
        if (r > 1)
            continue;
        if (r == 0)
            done = 1;
    } while (!done);
    return 1;
}
