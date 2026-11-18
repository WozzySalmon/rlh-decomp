/* pad_handle_state_change 0x1ac1f0: UNCHECKED (match_check.py: NO MATCH, 11 words differ, ours 344 words, original
 * 344; seven words in the actuator setup before the byte loop (the 1 and the base add come out swapped, the
 * address sum is associated base first, the 255/1 constants in other slots) and four where both actuator retry
 * tests put the compare in v0 not a0; nudges: a fence and a keep-alive asm on the case-7 id copy, an input-only
 * asm on flag so the act_align high half takes s3).
 * Called when a pad port's state changes (the port's note): clears the port's connection words, records the new term id (`id`) and the second argument, logs
 * which controller it is (a switch on the id: 1 mouse, 2 NEGI-CON, 3 KONAMI GUN, 4 standard, 5 analog (special), 6 NAMCO GUN, 7 analog (DualShock), 0x100 TSURI-CON,
 * 0x300 JOG-CON, else unknown) and fills the connection words (+0x164 .. +0x170); a standard pad (phase 2) is asked to change to analog mode (scePadSetMainMode,
 * retried until it succeeds or 100 failures), a DualShock is locked into its mode and put into analog-button mode (scePadInfoPressMode / scePadEnterPressMode),
 * and a phase 2 pad then has its actuators counted (scePadInfoAct) and aligned (scePadSetActAlign, the same retry); last the port's mode-changed byte is cleared.
 * Verified from the words and strings; the roles of the words are inferred (input.h). */
#include "input.h"
#include "system.h"

void pad_handle_state_change(int port, int i, int f)
{
    register int flag asm("$21");   /* pins: the original keeps the third argument in s5 (nothing else gave it) */
    register int id asm("$17");     /* and the id in s1 */
    PadPort *p;
    register int errors asm("$17");   /* and the retry count in s1 too: the id is dead before the first loop */
    int ok;
    PadPort *q;
    PadPort *r;
    PadPort *u;
    PadPort *w;
    const char *msg;
    int fourteen;

    flag = f;
    id = i;
    pad_clear_connection_state(port);
    p = &pad_ports[port];
    p->mode_id = id;
    *(int *)p->unknown_160 = flag;
    switch (id) {
    case 4:
        debug_printf("CTRL%d: STANDARD MODE CONTROLLER\n", port);
        p->connection[3] = id;
        p->connection[2] = 14;
        if (p->phase == 2) {
            if (flag) {
                int result;
                debug_printf("CTRL%d: TRYING TO CHANGE TO ANALOG MODE\n", port);
                errors = 0;
                p->mode_id = 0;
                *(int *)p->unknown_160 = 0;
                do {
                    result = scePadSetMainMode(port, 0, 1, 2);
                    ok = pad_wait_request_done(port);
                    if (!ok)
                        errors++;
                    if (!result)
                        errors++;
                } while (!result && errors < 100);
                if (errors >= 100)
                    debug_printf("CTRL%d: TOO MANY ERRORS TRYING TO CHANGE MODES\n", port);
                r = &pad_ports[port];
                r->status_hold = 6;
                r->status = 4;
            }
        } else {
            debug_printf("CTRL%d: CAN'T SWITCH MODES\n", port);
        }
        break;
    case 7:
        debug_printf("CTRL%d: ANALOG CONTROLLER\n", port);
        p->connection[0] = 1;
        if (p->phase == 2) {
            debug_printf("CTRL%d: NOT PANTHER\n", port);
            p->connection[3] = 8;
            p->connection[2] = 16;
            if (scePadSetMainMode(port, 0, 1, 3)) {
                pad_wait_request_done(port);
                p->status_hold = 6;
                p->status = 4;
            } else {
                debug_printf("CTRL%d: COULD NOT LOCK DOWN DUAL SHOCK MODE\n", port);
            }
            if (scePadInfoPressMode(port, 0)) {
                pad_wait_request_done(port);
                debug_printf("CTRL%d: ANALOG BUTTONS\n", port);
                if (scePadEnterPressMode(port, 0)) {
                    pad_wait_request_done(port);
                    debug_printf("CTRL%d: ANALOG BUTTON MODE ON\n", port);
                    q = &pad_ports[port];
                    q->connection[1] = 1;
                    q->connection[3] = 9;
                    q->connection[2] = 16;
                    q->status_hold = 2;
                    q->status = 4;
                } else {
                    debug_printf("CTRL%d: COULD NOT ENTER ANALOG BUTTON MODE\n", port);
                }
            } else {
                debug_printf("CTRL%d: NO ANALOG BUTTONS\n", port);
            }
        } else {
            fourteen = 14;
            { int cid = id; asm volatile("" ::: "memory"); /* nudge: id read first */
              p->connection[2] = fourteen;
              p->connection[3] = cid;
              msg = "CTRL%d: CAN'T SWITCH MODES\n";
              asm volatile("" : : "r"(cid)); /* nudge: keep the id copy live past its store */ }
            msg = "CTRL%d: CAN'T SWITCH MODES\n";
            debug_printf(msg, port);
            debug_printf("CTRL%d: ANALOG TYPE 2 CONTROLLER\n", port);
        }
        break;
    case 1:
        debug_printf("CTRL%d: MOUSE CONTROLLER\n", port);
        p->connection[3] = id;
        p->connection[2] = 2;
        break;
    case 2:
        debug_printf("CTRL%d: NEGI-CON CONTROLLER\n", port);
        p->connection[3] = id;
        p->connection[2] = 8;
        p->connection[0] = 1;
        break;
    case 3:
        debug_printf("CTRL%d: KONAMI GUN CONTROLLER\n", port);
        p->connection[3] = id;
        p->connection[2] = id;
        break;
    case 5:
        debug_printf("CTRL%d: ANALOG CONTROLLER (SPECIAL)\n", port);
        p->connection[3] = id;
        p->connection[2] = 14;
        p->connection[0] = 1;
        break;
    case 6:
        debug_printf("CTRL%d: NAMCO GUN CONTROLLER", port);
        p->connection[3] = 6;
        p->connection[2] = 6;
        break;
    case 0x100:
        debug_printf("CTRL%d: TSURI-CON (FISHING) CONTROLLER\n", port);
        p->connection[2] = 0;
        p->connection[3] = 11;
        break;
    case 0x300:
        debug_printf("CTRL%d: JOG-CON CONTROLLER\n", port);
        p->connection[2] = 0;
        p->connection[3] = 12;
        break;
    default:
        debug_printf("CTRL%d: UNKNOWN CONTROLLER -- Pad ID = %d\n", port, id);
        u = &pad_ports[port];
        u->connection[3] = 0;
        u->connection[2] = 0;
        break;
    }
    p = &pad_ports[port];
    if (p->phase == 2) {
        int i;
        register int always asm("$4");
        unsigned char *base;
        if (!scePadInfoAct(port, 0, -1, 0)) goto act_no_actuators;
        debug_printf("CTRL%d: ACTUATOR(S) FOUND {ASSUMING 2}\n", port);
        errors = 0;
        p->act_align[1] = 1;
        always = 1;
        p->act_align[0] = 0;
        base = (unsigned char *)pad_ports[0].act_align;
        asm("" : "=r"(base) : "0"(base)); /* nudge: keep the global part of the address */
        for (i = 3; i >= 0; i--)
            base[port * sizeof(PadPort) + 2 + 3 - i] = 255;
        if (!always) goto act_align_fail_print;

        {
        int result;
        do {
            result = scePadSetActAlign(port, 0, (unsigned char *)pad_ports[port].act_align);
            ok = pad_wait_request_done(port);
            if (!ok)
                errors++;
            if (!result)
                errors++;
        } while (!result && errors < 100);
        }
        asm volatile("" : : "r"(flag)); /* nudge: keep s5 busy so the act_align hi takes s3 */
act_failed:
        if (errors >= 100)
act_align_fail_print:
            debug_printf("CTRL%d: ACTUATER ALIGN FAILED\n", port);
        w = &pad_ports[port];
        w->status_hold = 8;
        w->status = 4;
    goto act_join;
act_no_actuators:
    debug_printf("CTRL%d: NO ACTUATORS\n", port);
    goto act_join;
} else {
    debug_printf("CTRL%d: ACTUATORS NOT SUPPORTED FOR THIS CONTROLLER\n", port);
}
act_join:
    pad_ports[port].mode_changed = 0;
}
