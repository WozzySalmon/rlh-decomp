/* player_build_input 0x198098: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since the two left-stick saves were split into a pinned f1/f0 pair with two identity asms, the positive/negative 0x80/0x100 tests kept their own store paths with a copied f3 and a fresh zero in f0, the likely branch's pad-base setup moved into its delay slot, the state-1 and last state-2 arms got their original branch order, and the second axis' gp-relative read/store went through an OWN alias).
 * builds the mapped pad word (scheme table, sticks, double-tap tracker) and sends it to the actor as message 0x73. */
#include "rlh.h"
OWN(0x411278, float stick_prev1_gp);
#include "actor.h"
#include "gameplay.h"
#include "input.h"
#include "pad_input.h"
#include "screen.h"
#include "screenfx.h"
#include "system.h"
#include "camera_actor.h"

static __inline__ float dupf(float x) { return x; }

void player_build_input(Actor *actor)
{
    unsigned int out;
    /* nudge: the pad's pressed word lives in $18 across the calls in the original. */
    register unsigned int pressed asm("$18") = 0;
    unsigned int held = 0;
    unsigned int now;
    PadMapRow *row, *end;
    unsigned int n;
    unsigned char scheme;
    int i;

    for (i = 13; i >= 0; i--) {
        pressed |= pad_ports[0].word_108;
        held |= pad_ports[0].buttons;
    }
    out = 0;
    if (cinematic_ready() && !cinematic_input_allowed)
        return;
    if (continue_open)
        return;

    row = control_scheme_tables[pad_ports[0].control_scheme];
    end = row + 14;
    do {
        if (pressed & row->mask)
            out |= row->pressed_bits;
        if (held & row->mask)
            out |= row->held_bits;
        row++;
    } while ((int)row < (int)end);
    {
        PadPort *pad = &pad_ports[0];

        if ((*(long *)&pad->buttons & 3) == 3) {
            if ((pad + 0)->word_108 & 0x200)
                pad_toggle_flag = pad_toggle_flag ^ 1;
        }
    }
    if (ACTOR_HEALTH(controlled_actor) > 0) {
        scheme = pad_ports[0].control_scheme;
        {
            /* nudge: the two saved axes stay in $f1/$f0; the two tied asms keep the
             * first store in the branch's delay slot. */
            register float saved0 asm("$f1");
            register float saved1 asm("$f0");
            saved0 = *(float *)&pad_ports[0].extra[0];
            asm("" : "=f"(saved0) : "0"(saved0));
            asm("" : "=f"(saved0) : "0"(saved0));
            saved1 = *(float *)&pad_ports[0].extra[1];
            pad_stick_prev[0] = saved0;
            stick_prev1_gp = saved1;
        }
        if (scheme == 1)
            pad_analog_mode = scheme;
        else
            pad_analog_mode = 0;
        if (pad_analog_mode != 0) {
            if (pressed & 1)
                out |= 0x100;
            else if (pressed & 2)
                out |= 0x80;
        } else {
            /* nudge: the original compares the two saved stick axes in $f1/$f0. */
            register float prev0 asm("$f1") = pad_stick_prev[0];
            register float prev1 asm("$f0") = pad_stick_prev[1];
            register float zero asm("$f2") = 0.0f;

            /* nudge: copy prev1 into $f3 to fill the mtc1 hazard slot. */
            register float copy1 asm("$f3");
            asm("" : "=f"(prev1) : "0"(prev1));
            copy1 = dupf(prev1);
            if (!(zero < copy1)) {
                if (zero < prev0)
                    out |= 0x80;
            } else {
                unsigned int bits = out;
                /* nudge: keep this arm's 0x80 store separate from the other arm's. */
                asm("" : "=r"(bits) : "0"(bits));
                out = bits | 0x80;
            }
            if (copy1 < 0.0f)
                out |= 0x100;
            else if (prev0 < 0.0f)
                out |= 0x100;
        }
        {
            PadPort *pad = &pad_ports[0];
            float right_y, right_x;
            /* nudge: the right-stick zero is in $f2 before the axis loads. */
            register float rz asm("$f2") = 0.0f;
            /* nudge: keep the live pressed word out of $18's scratch uses. */
            asm volatile("" : : "r"(pressed));
            right_y = *(float *)&pad->extra[3];
            right_x = *(float *)&pad->extra[2];

            pad_stick_prev[1] = right_y;
            pad_stick_prev[0] = right_x;
            if (right_y < rz)
                out |= 0x1004;
            if (rz < right_y)
                out |= 0x1008;
            if (rz < right_x)
                out |= 0x1020;
            if (right_x < rz)
                out |= 0x1010;
        }
    }
    if (held & 2)
        out |= 2;

    now = clock_accumulate_elapsed();
    for (n = 3; n != -1; n--) {
        unsigned int start = out;
        int state;
        /* nudge: the double-tap strength flag is kept in $18 across libgcc calls. */
        register int strong asm("$18");

        if (((start ^ 1) & 1) != 0) {
            if (start & double_taps[n].mask)
                double_taps[n].state = 3;
            else
                double_taps[n].state = 0;
            continue;
        }
        if (start & double_taps[n].mask) {
            double d;
            if (!(start & 0x1000))
                goto strong_on;
            strong = 0;
            d = pad_stick_prev[0];
            if (d < 0.0)
                d = dpsub(0.0, d);
            if (d > 0.9990000128746033)
                goto strong_on;
            d = stick_prev1_gp;
            if (d < 0.0)
                d = dpsub(0.0, d);
            if (d > 0.9990000128746033) {
            strong_on:
                strong = 1;
            }
        } else {
            strong = 0;
        }
        state = double_taps[n].state;
        if (start & double_taps[n].mask) {
            if (state == 0) {
                double_taps[n].time = now;
                state = strong ? 1 : 4;
            }
            if (state == 4) {
                if (strong) {
                    state = 1;
                    double_taps[n].time = now;
                } else if ((float)(now - double_taps[n].time) * 0.01f < 125.0f) {
                    out = start ^ double_taps[n].mask;
                } else {
                    state = 3;
                }
            }
            if (state == 1) {
                if (!strong) {
                    state = 2;
                } else if ((float)(now - double_taps[n].time) * 0.01f < 125.0f) {
                    out = out ^ double_taps[n].mask;
                } else {
                    state = 3;
                }
            }
            if (state != 2) {
                double_taps[n].state = state;
                continue;
            }
            if (strong) {
                state = 3;
                out |= 0x2000;
            } else if ((float)(now - double_taps[n].time) * 0.01f < 250.0f) {
                out = out ^ double_taps[n].mask;
            } else {
                state = 3;
            }
        } else {
            if (state == 1) {
                double_taps[n].time = now;
                state = 2;
            }
            if (state == 2) {
                if ((float)(now - double_taps[n].time) * 0.01f > 250.0f)
                    state = 3;
            }
            if (state == 3)
                state = 0;
        }
        double_taps[n].state = state;
    }
    actor_send_message(actor, 0, 0x73, (int)&out, 0);
}
