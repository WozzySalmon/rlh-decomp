/* screen63_input 0x175818: byte for byte the original's (match_check.py: MATCH, 2026-11-17, tied the shared count
 * to a register with empty asms in both entry paths and the pop block, and pinned the constant 63 to a1 so it is
 * emitted before the index).
 * Watches controller 1. Skipped while the player
 * is hidden in a fade, as the original tests. A controller that is back
 * (status 1) pops screen 0x3f; one that is gone (status 2) clears the pad
 * state, freezes sound and pushes screen 0x3f (verified). */
#include "screen.h"
#include "gameplay.h"

OWN(0x40fc7c, unsigned char screen_count);
OWN(0x40fedc, int controller_state);

void screen63_input(void)
{
    int status;
    unsigned char n;
    int idx;
    /* nudge: the original materialises 63 in a1 before the index in the shared pop test */
    register int want asm("$5");
    /* nudge: the original has the stack's address in a0 before the shared pop test, set in each path */
    register int *stk asm("$4");

    if (controlled_actor
        && (!fade_idle() || pad_check_hold)
        && (controlled_actor->flags & 0x200000)
        && game_state != 0)
        return;

    status = pad_status(0);
    if (controller_state == 2) {
        if (status != 1) {
            do {
                wait_vblank();
            } while (pad_status(0) != 1);
        }
        n = screen_count;
        /* nudge: keeps the count load ahead of the stack address in this path */
        asm("" : "=r"(n) : "0"(n));
        stk = screen_stack;
        controller_state = 0;
        goto pop;
    }
    if ((unsigned int)status >= 5)
        return;
    switch (status) {
    case 1:
        n = screen_count;
        asm volatile("" ::: "memory");
        stk = screen_stack;
    pop:
        /* nudge: ties the count to a register so 63 is emitted first in the pop test */
        asm("" : "=r"(n) : "0"(n));
        idx = n - 1;
        want = 63;
        if (stk[idx] != want)
            break;
        if (n < 2) {
            sound_resume_all(1);
            game_sub_mode = 0;
        }
        screen_pop();
        break;
    case 2:
        pad_clear_button_state(0);
        pad_clear_analog_state(0);
        if (!fade_idle())
            screen_fade(0.0f);
        if (screen_stack[screen_count - 1] != 63) {
            sound_resume_all(1);
            sound_pause_all(1);
            screen_push_enter(63, 1);
        }
        break;
    case 0:
    case 3:
    case 4:
        break;
    }
}
