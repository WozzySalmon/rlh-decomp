/* pad_status 0x1abfa0: polls one port's pad state and returns the port's status code (0 none, 2 just disconnected, 4 ready, 1 otherwise), kept in PadPort.status; re-queries the mode (and runs pad_handle_state_change) on a stable or ready pad whose mode changed. While status_hold is nonzero it counts down and returns the old status (verified; the state numbers are libpad's scePadState*). */
#include "input.h"
#include "system.h"

int pad_status(int port)
{
    PadPort *p = &pad_ports[port];
    int modes[4];
    int state, result;

    if (p->status_hold != 0) {
        p->status_hold = p->status_hold - 1;
        return p->status;
    }
    result = 1;
    state = scePadGetState(port, 0);
    switch (state) {
    case 0:
        p->mode_id = -1;
        p->mode_changed = 1;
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
    case 2:
        p->phase = 1;
        if (pad_query_mode_changed(port, &modes[0], &modes[1]) == 1 || p->mode_changed == 1) {
            debug_printf("CTRL%d: INSERT NEW CONTROLLER CTP1\n", port);
            result = 4;
            pad_handle_state_change(port, modes[0], modes[1]);
        }
        break;
    case 5:
        result = 4;
        break;
    case 6:
        p->phase = 2;
        if (pad_query_mode_changed(port, &modes[2], &modes[3]) == 1 || p->mode_changed == 1) {
            debug_printf("CTRL%d: INSERT NEW CONTROLLER CTP2\n", port);
            result = 4;
            pad_handle_state_change(port, modes[2], modes[3]);
        }
        break;
    case 7:
        result = 0;
        debug_printf("Port #%d: Communication error detected... state = scePadStateError\n", port);
        break;
    default:
        result = 0;
        debug_printf("Port#%d:%08X Unknown state detected\n", port, state);
        break;
    }
    if (p->status_hold == 0)
        p->status = result;
    else
        result = p->status;
    return result;
}
