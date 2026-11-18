/* pad_init_ports 0x1ab5e0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Clears the two pad ports (1024 bytes), initialises libpad (scePadInit; on failure logs "Can't init module pad #%d" and exits to the kernel), then
 * for each port: clears its connection state, opens it (scePadPortOpen with the port's record as the buffer; a failure logs and sets the disabled
 * flag), clears the button and analog state, sets the mode-changed byte, resets the rumble cue, the status words and the motor timers, and opens
 * the port's actuator record (pad_open_port, value 30); last it waits for the ports to settle (a tail call). Verified from the words. */
#include "input.h"
#include "system.h"

void pad_init_ports(void)
{
    int port;
    PadPort *p;
    RumbleCue *cue;
    PadRecord *actuator;

    memset(pad_ports, 0, 1024);
    if (!scePadInit(0)) {
        debug_printf("Can't init module pad #%d\n", 0);
        libc_exit_to_kernel(0);
    }
    p = pad_ports;
    cue = rumble_cues;
    actuator = pad_actuators;
    for (port = 0; port < 2; port++, p++, cue++, actuator++) {
        pad_clear_connection_state(port);
        if (scePadPortOpen(port, 0, p) != 1) {
            debug_printf("Failed to open port %d\n", port);
            p->disabled = 1;
        } else {
            p->disabled = 0;
        }
        pad_clear_button_state(port);
        pad_clear_analog_state(port);
        p->mode_changed = 1;
        *(int *)&cue->level = 0;    /* written as a word: with the float member the scheduler moves this store later (verified) */
        p->status_hold = 6;
        p->status = 0;
        cue->pending = 0;
        p->large_level_f = 0;
        p->large_decay = 0;
        p->large_time = 0;
        p->small_time = 0;
        p->small_on = 0;
        p->buttons_up_last = 0xffff;
        pad_open_port(actuator, port, 0, 30);
    }
    pad_wait_all_ports_settled();
}
