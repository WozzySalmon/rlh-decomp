/* pad_wait_state_settled 0x1ab7a8: UNCHECKED (match_check.py: NO MATCH, 46 words differ, ours 68 words, original 75; the original is a compare tree on the state (a switch of cases 0, 1, 2, 5, 6, 7 compiled without a jump table, which no switch I wrote reproduced: each got a table), written here as nested ifs, whose branches and delay slots differ). 10 runs.
 * Polls scePadGetState for the port until it settles (the port's note): state 0 (not connected) logs it and finishes, state 2 (finding the
 * pad) sets the port's phase to 1 and finishes, state 6 (stable) sets the phase to 2 and finishes, state 7 (error) logs it and returns 0; states 1 and 5
 * and the others keep waiting. Returns 1 once it settled (verified from the words; the state names are inferred from libpad). */
#include "input.h"
#include "system.h"

int pad_wait_state_settled(int port)
{
    PadPort *p = &pad_ports[port];
    int done = 0;
    int state;

    do {
        state = scePadGetState(port, 0);
        if (state != 5) {
            if (state < 6) {
                if (state != 1) {
                    if (state < 2) {
                        if (state == 0) {
                            debug_printf("Port #%d: Controller is not connected\n", port);
                            done = 1;
                        }
                    } else if (state == 2) {
                        p->phase = 1;
                        done = 1;
                    }
                }
            } else if (state == 7) {
                debug_printf("Port #%d: Communication error detected\n", port);
                return 0;
            } else if (state < 7) {
                p->phase = 2;
                done = 1;
            }
        }
    } while (!done);
    return done;
}
