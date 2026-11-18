/* screen43_input 0x17abe0: byte for byte the original's (match_check.py: MATCH, 2026-11-16, the digit choice is a
 * nested ?: chain, which puts the joins at the value's use so reorg annuls the second test (optimize_skip), and
 * actor_send_message is called through a void cast, which frees v0 for the solved store).
 * The keypad's input. While the check timer runs it counts down 1/30 a
 * update and, at 0, judges the entered code (right: tells the actor message 105 and closes;
 * wrong: clears it, buzzes 346). Otherwise Triangle (0x800) closes, a pad bit 0x10, 0x20, 0x80 or
 * 0x40 (digit 4, 3, 2, 1; the keypad's face buttons) appends a digit with sound 343 and, once the
 * number has as many digits as the code, starts the 0.5 s timer. Then the controller check (verified). */
#include "screen.h"
#include "keypad.h"
#include "actor.h"


void screen43_input(void)
{
    int digit;
    int pressed;
    float timer;
    float next;

    timer = keypad.check_timer;
    if (0.0f < timer) {
        next = timer - 0.033333335f;
        keypad.check_timer = next;
        if (!(next <= 0.0f))
            return;
        if (keypad.entered == keypad.code) {
            /* the void cast is the original's: with actor_send_message's int
             * result unread, v0 stays free for the solved store below */
            ((void (*)(Actor *, Actor *, int, int, void *))actor_send_message)(keypad.target, 0, 105, 0, 0);
            keypad.solved = 1;
            screen_pop();
        } else {
            keypad.check_timer = 0.0f;
            keypad.entered = 0;
            ui_sound_play(0x15a);
        }
        return;
    }
    pressed = pad_pressed;
    if (pressed & 0x800) {
        keypad.solved = 0;
        screen_pop();
        return;
    }
    if (pressed & 0xf0) {
        /* one ?: chain, as the original has it: the join is the value's use, which
         * is what makes reorg annul the second test (bnel) */
        digit = (pressed & 0x10) ? 4 : ((pressed & 0x20) ? 3 : ((pressed & 0x80) ? 2 : 1));
        keypad.entered = keypad.entered * 10 + digit;
        ui_sound_play(0x157);
        if (digit_count(keypad.entered) == digit_count(keypad.code))
            keypad.check_timer = 0.5f;
    }
    screen63_input();
}
