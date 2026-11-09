/* pad_wait_state_settled 0x1ab7a8: byte for byte the original's (match_check.py: MATCH, 2026-11-09).
 * Polls scePadGetState for the port until it settles (the port's note): state 0 (not connected) logs it and finishes,
 * state 2 (finding the pad) sets the port's phase to 1 and finishes, state 6 (stable) sets the phase to 2 and
 * finishes, state 7 (error) logs it and returns 0; states 1 and 5 and the others keep waiting. Returns 1 once it
 * settled (verified from the words; the state names are inferred from libpad).
 * The shape is the original's own: a compare tree over the states whose case bodies sit after it, each ending in an
 * explicit `goto next` (the original is a switch's case tree; a `switch` here gets a jump table from this compiler,
 * six cases, and nested ifs put the bodies inline in another order), plus the body order and `done`/`phase` order
 * below — all of them verified by the instruction-for-instruction compare. */
#include "input.h"
#include "system.h"

int pad_wait_state_settled(int port)
{
    PadPort *p = &pad_ports[port];
    int done = 0;
    int state;

    do {
        state = scePadGetState(port, 0);
        if (state == 5)
            goto next;
        if (state < 6) {
            if (state == 1)
                goto next;
            if (state < 2) {
                if (state == 0)
                    goto not_connected;
            } else if (state == 2) {
                goto phase1;
            }
        } else if (state == 7) {
            goto comm_error;
        } else if (state < 7) {
            goto phase2;
        }
        goto next;
not_connected:
        done = 1;
        debug_printf("Port #%d: Controller is not connected\n", port);
        goto next;
phase2:
        done = 1;
        p->phase = 2;
        goto next;
phase1:
        p->phase = 1;
        done = 1;
        goto next;
comm_error:
        debug_printf("Port #%d: Communication error detected\n", port);
        return 0;
next:   ;
    } while (!done);
    return done;
}
