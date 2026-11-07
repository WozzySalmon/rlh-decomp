/* player_build_input 0x198098: builds the mapped pad word (scheme table, sticks,
 * double-tap tracker) and sends it to the actor as message 0x73. */
#include "actor.h"
#include "gameplay.h"
#include "input.h"
#include "pad_input.h"
#include "screen.h"
#include "screenfx.h"
#include "system.h"
#include "camera_actor.h"

static float elapsed_ms(unsigned int now, int then)
{
    return (float)(now - then) * 0.01f;      /* the frame clock's ticks (unit inferred) */
}

void player_build_input(Actor *actor)
{
    unsigned int out = 0;
    unsigned int pressed = pad_ports[0].word_108;
    unsigned int held = pad_ports[0].buttons;
    PadMapRow *row, *end;
    unsigned int now;
    int i;

    if (cinematic_ready() && !cinematic_input_allowed)
        return;
    if (continue_open)
        return;

    row = control_scheme_tables[control_scheme];
    end = row + 14;
    for (; row < end; row++) {
        if (pressed & row->mask)
            out |= row->pressed_bits;
        if (held & row->mask)
            out |= row->held_bits;
    }
    if ((held & 3) == 3) {
        if (pad_ports[0].word_108 & 0x200)
            pad_toggle_flag = pad_toggle_flag ^ 1;
    }
    if (ACTOR_HEALTH(controlled_actor) > 0) {
        pad_stick_prev[0] = pad_sticks[0];
        pad_stick_prev[1] = pad_sticks[1];
        if (control_scheme == 1)
            pad_analog_mode = 1;
        else
            pad_analog_mode = 0;
        if (pad_analog_mode == 0) {
            if (pad_stick_prev[1] > 0.0f || pad_stick_prev[0] > 0.0f)
                out |= 0x80;
            if (pad_stick_prev[1] < 0.0f || pad_stick_prev[0] < 0.0f)
                out |= 0x100;
        } else if (pressed & 1) {
            out |= 0x100;
        } else if (pressed & 2) {
            out |= 0x80;
        }
        pad_stick_prev[1] = pad_stick_right[1];
        pad_stick_prev[0] = pad_stick_right[0];
        if (pad_stick_right[1] < 0.0f)
            out |= 0x1004;
        if (pad_stick_right[1] > 0.0f)
            out |= 0x1008;
        if (pad_stick_right[0] > 0.0f)
            out |= 0x1020;
        if (pad_stick_right[0] < 0.0f)
            out |= 0x1010;
    }
    if (held & 2)
        out |= 2;

    now = clock_accumulate_elapsed();
    for (i = 3; i >= 0; i--) {
        DoubleTap *t = &double_taps[i];
        unsigned int start = out;
        int state, strong;

        if (!(start & 1)) {
            if (start & t->mask)
                t->state = 3;
            else
                t->state = 0;
            continue;
        }
        if (!(start & t->mask)) {
            strong = 0;
        } else if (!(start & 0x1000)) {
            strong = 1;
        } else {
            double d;
            strong = 0;
            d = pad_stick_prev[0];
            if (d < 0.0)
                d = dpsub(0.0, d);
            if (d > 0.9990000128746033) {
                strong = 1;
            } else {
                d = pad_stick_prev[1];
                if (d < 0.0)
                    d = dpsub(0.0, d);
                if (d > 0.9990000128746033)
                    strong = 1;
            }
        }
        state = t->state;
        if (!(start & t->mask)) {
            if (state == 1) {
                t->time = now;
                state = 2;
            }
            if (state == 2) {
                if (elapsed_ms(now, t->time) > 250.0f)
                    state = 3;
            }
            if (state == 3)
                state = 0;
            t->state = state;
            continue;
        }
        if (state == 0) {
            t->time = now;
            state = strong ? 1 : 4;
        }
        if (state == 4) {
            if (strong) {
                state = 1;
                t->time = now;
            } else if (elapsed_ms(now, t->time) < 125.0f) {
                out = start ^ t->mask;
            } else {
                state = 3;
            }
        }
        if (state == 1) {
            if (strong) {
                if (elapsed_ms(now, t->time) < 125.0f)
                    out = out ^ t->mask;
                else
                    state = 3;
            } else {
                state = 2;
            }
        }
        if (state != 2) {
            t->state = state;
            continue;
        }
        if (strong) {
            state = 3;
            out |= 0x2000;
        } else if (elapsed_ms(now, t->time) < 250.0f) {
            out = out ^ t->mask;
            state = 2;
        } else {
            state = 3;
        }
        t->state = state;
    }
    actor_send_message(actor, 0, 0x73, (int)&out, 0);
}
