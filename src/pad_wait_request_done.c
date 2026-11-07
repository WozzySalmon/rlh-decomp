/* pad_wait_request_done 0x1ab738: polls the port's pad request until it completes (1) or fails (0) (verified: request state 0 is complete, 1 failed, anything else keeps waiting). */
#include "input.h"

int pad_wait_request_done(int port)
{
    for (;;) {
        int r = scePadGetReqState(port, 0);

        if (r == 1)
            return 0;
        if (r == 0)
            return 1;
    }
}
