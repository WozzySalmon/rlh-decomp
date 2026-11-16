/* pad_status 0x1abfa0: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since each case and the
 * exit rebuild the port's address in their own pointer (p0, p2, p6, pe) as the original's blocks do, the cases in
 * the original's order (7, 0, 1, 5, 2, 6), result set before the hold test, and modes[1] read into a local before
 * the first pad_handle_state_change call).
 * Polls one port's pad state and returns the port's status code (0 none, 2 just disconnected, 4 ready, 1
 * otherwise), kept in PadPort.status; re-queries the mode (and runs pad_handle_state_change) on a stable or ready
 * pad whose mode changed. While status_hold is nonzero it counts down and returns the old status (verified; the
 * state numbers are libpad's scePadState*). */
#include "input.h"
#include "system.h"

int pad_status(int port)
{
    PadPort *p = &pad_ports[port];
    PadPort *p0, *p2, *p6, *pe;
    int modes[4];
    int state, result, m1;

    result = 1;
    if (p->status_hold != 0) {
        p->status_hold = p->status_hold - 1;
        return p->status;
    }
    state = scePadGetState(port, 0);
    switch (state) {
    case 7:
        result = 0;
        debug_printf("Port #%d: Communication error detected... state = scePadStateError\n", port);
        break;
    case 0:
        p0 = &pad_ports[port];
        p0->mode_changed = 1;
        p0->mode_id = -1;
        pad_clear_connection_state(port);
        result = 2;
        debug_printf("Port #%d: Disconnect... state = scePadStateDiscon\n", port);
        break;
    case 1:
        result = 0;
        debug_printf("**************************************************\n");
        debug_printf("**************************************************\n");
        debug_printf("*************** BUG BUG BUG BUG ******************\n");
        debug_printf("**************************************************\n");
        debug_printf("**************************************************\n");
        debug_printf("Port #%d: Controller found (processing continuing)... state = scePadStateFindPad\n", port);
        break;
    case 5:
        result = 4;
        break;
    case 2:
        p2 = &pad_ports[port];
        p2->phase = 1;
        if (pad_query_mode_changed(port, &modes[0], &modes[1]) == 1 || p2->mode_changed == 1) {
            debug_printf("CTRL%d: INSERT NEW CONTROLLER CTP1\n", port);
            result = 4;
            m1 = modes[1];   /* read first: puts the loads in the original's order */
            pad_handle_state_change(port, modes[0], m1);
        }
        break;
    case 6:
        p6 = &pad_ports[port];
        p6->phase = 2;
        if (pad_query_mode_changed(port, &modes[2], &modes[3]) == 1 || p6->mode_changed == 1) {
            debug_printf("CTRL%d: INSERT NEW CONTROLLER CTP2\n", port);
            result = 4;
            pad_handle_state_change(port, modes[2], modes[3]);
        }
        break;
    default:
        result = 0;
        debug_printf("Port#%d:%08X Unknown state detected\n", port, state);
        break;
    }
    pe = &pad_ports[port];
    if (pe->status_hold != 0)
        result = pe->status;
    else
        pe->status = result;
    return result;
}
