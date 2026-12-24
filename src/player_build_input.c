/* player_build_input 0x198098: byte for byte the original's (match_check.py: MATCH, 2026-12-24, since the last stick
 * is two variables, the word at the start of a tap is a local copy, and one variable holds the pressed buttons and
 * then whether a tap is hard).
 * Builds the player's input word from pad 0 and sends it to the actor as message 0x73
 * (verified): the control scheme's table maps the buttons pressed and held; while the controlled actor lives, the left
 * stick (or two buttons, in scheme 1) gives 0x80 and 0x100, and the right one the four directions with 0x1000. L1, L2
 * and a fresh L3 flip a switch. Then the four bits of double_taps: with bit 0 down, a bit pressed hard twice in a row
 * adds 0x2000, and until that is settled the bit itself is held back. Nothing in a cinematic that takes no input, or
 * on the continue screen. */
#include "actor.h"
#include "gameplay.h"
#include "input.h"
#include "pad_input.h"
#include "screen.h"
#include "screenfx.h"
#include "system.h"
#include "camera_actor.h"

#define PAD ((PadPortWide *)pad_ports)
/* how long ago the tap's phase began */
#define ELAPSED(tap) ((float)(now - (tap).time) * 0.01f)

static __inline__ double size_of(double v)
{
    return v < 0.0 ? -v : v;
}

void player_build_input(Actor *actor)
{
    unsigned int out;
    unsigned int pressed = 0;       /* the pad's; below, whether a tap is a hard one (verified: one register for both) */
    unsigned int held = 0;
    unsigned int now;
    unsigned int n;
    PadMapRow *rows;
    int i;

    for (i = 0; i < 14; i++) {
        pressed |= pad_ports[0].pressed;
        held |= PAD->buttons.word;
    }
    out = 0;
    if (cinematic_ready() && !cinematic_input_allowed)
        return;
    if (continue_open)
        return;
    rows = control_scheme_tables[pad_ports[0].control_scheme];
    for (i = 0; i < 14; i++) {
        if (pressed & rows[i].mask)
            out |= rows[i].pressed_bits;
        if (held & rows[i].mask)
            out |= rows[i].held_bits;
    }
    if ((PAD->buttons.wide & 3) == 3) {
        if (pad_ports[0].pressed & 0x200)
            pad_toggle_flag ^= 1;
    }
    if (ACTOR_HEALTH(controlled_actor) > 0) {
        pad_stick_seen_x = PAD->left_stick[0];
        pad_stick_seen_y = PAD->left_stick[1];
        if (pad_ports[0].control_scheme == 1)
            pad_analog_mode = 1;
        else
            pad_analog_mode = 0;
        if (pad_analog_mode) {
            if (pressed & 1)
                out |= 0x100;
            else if (pressed & 2)
                out |= 0x80;
        } else {
            if (pad_stick_seen_y > 0.0f || pad_stick_seen_x > 0.0f)
                out |= 0x80;
            if (pad_stick_seen_y < 0.0f || pad_stick_seen_x < 0.0f)
                out |= 0x100;
        }
        pad_stick_seen_x = PAD->right_stick[0];
        pad_stick_seen_y = PAD->right_stick[1];
        if (pad_stick_seen_y < 0.0f)
            out |= 0x1004;
        if (pad_stick_seen_y > 0.0f)
            out |= 0x1008;
        if (pad_stick_seen_x > 0.0f)
            out |= 0x1020;
        if (pad_stick_seen_x < 0.0f)
            out |= 0x1010;
    }
    if (held & 2)
        out |= 2;
    now = clock_accumulate_elapsed();
    n = 4;
    while (n--) {
        unsigned int start = out;
        int state;

        if ((start ^ 1) & 1) {
            if (start & double_taps[n].mask)
                double_taps[n].state = 3;
            else
                double_taps[n].state = 0;
        } else {
            if (start & double_taps[n].mask) {
                if (start & 0x1000)
                    pressed = size_of(pad_stick_seen_x) > 0.9990000128746033 || size_of(pad_stick_seen_y) > 0.9990000128746033;
                else
                    pressed = 1;
            } else {
                pressed = 0;
            }
            state = double_taps[n].state;
            if (start & double_taps[n].mask) {
                if (state == 0) {
                    double_taps[n].time = now;
                    state = pressed ? 1 : 4;
                }
                if (state == 4) {
                    if (pressed) {
                        state = 1;
                        double_taps[n].time = now;
                    } else if (ELAPSED(double_taps[n]) < 125.0f) {
                        out = start ^ double_taps[n].mask;
                    } else {
                        state = 3;
                    }
                }
                if (state == 1) {
                    if (!pressed)
                        state = 2;
                    else if (ELAPSED(double_taps[n]) < 125.0f)
                        out ^= double_taps[n].mask;
                    else
                        state = 3;
                }
                if (state == 2) {
                    if (pressed) {
                        state = 3;
                        out |= 0x2000;
                    } else if (ELAPSED(double_taps[n]) < 250.0f) {
                        out ^= double_taps[n].mask;
                    } else {
                        state = 3;
                    }
                }
            } else {
                if (state == 1) {
                    double_taps[n].time = now;
                    state = 2;
                }
                if (state == 2) {
                    if (ELAPSED(double_taps[n]) > 250.0f)
                        state = 3;
                }
                if (state == 3)
                    state = 0;
            }
            double_taps[n].state = state;
        }
    }
    actor_send_message(actor, 0, 0x73, (int)&out, 0);
}
