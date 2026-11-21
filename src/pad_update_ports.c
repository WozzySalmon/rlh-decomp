/* pad_update_ports 0x1ab9c8: the per-frame pad update. For each enabled port: a failed request clears its state
 * and after 16 failures closes and reopens the port; a pad that is not ready clears its state (and runs the
 * controller-removed screen check); a ready one is read with scePadRead, its button word remapped for modes 5 and
 * 2, its sticks and pressure stored, and the button edges, rumble and stick floats worked out (verified from the
 * disassembly). */
#include "input.h"
#include "system.h"
#include "screen.h"
#include "weapon.h"

/* the original reaches these gp-relative: this file's own data (OWN; scripts/own_fix.py, 2026-11-21) */
OWN(0x4102ec, int pad_failed_reads);

/* the controller-removed check the original runs at these two places */
static void controller_removed_check(void)
{
    screen63_input();
}

void pad_update_ports(void)
{
    int port;

    for (port = 0; port < 2; port++) {
        PadPort *p = &pad_ports[port];
        unsigned int s0;
        int n;

        if (p->disabled)
            continue;
        if (!pad_wait_request_done(port)) {
            pad_clear_button_state(port);
            pad_clear_analog_state(port);
            pad_failed_reads++;
            if (pad_failed_reads < 16)
                continue;
            debug_printf("***CONTROLLER SHUTDOWN & RE-INIT***\n");
            scePadPortClose(port, 0);
            if (scePadPortOpen(port, 0, p) == 1) {
                p->disabled = 0;
            } else {
                debug_printf("Failed to open port %d\n", port);
                p->disabled = 1;
            }
            pad_failed_reads = 0;
            continue;
        }
        if (pad_status(port) != 1) {
            pad_clear_button_state(port);
            pad_clear_analog_state(port);
            if (game_sub_mode != 0 || (update_counter != 0 && update_counter % 30 == 0))
                controller_removed_check();
            continue;
        }
        p->buttons_last = p->buttons;
        p->buttons_up_last = p->buttons_up;
        n = scePadRead(port, 0, pad_read_buffer);
        if (n > 0) {
            unsigned int v;

            s0 = ((pad_read_buffer[2] << 8) | pad_read_buffer[3]) ^ 0xffff;
            if (p->connection[3] == 5) {
                v = s0 & 0xff61;
                if (s0 & 2) v |= 4;
                if (s0 & 4) v |= 0x80;
                if (s0 & 8) v |= 0x10;
                if (s0 & 0x10) v |= 8;
                if (s0 & 0x80)
                    v |= 2;
                s0 = v;
            } else if (p->connection[3] == 2) {
                unsigned char a = pad_read_buffer[7], b = pad_read_buffer[5];

                v = s0 & 0xff93;
                if (s0 & 0x20) v |= 0x40;
                pad_read_buffer[5] = a;
                pad_read_buffer[7] = b;
                if (s0 & 8) v |= 4;
                s0 = v;
            }
            if (p->connection[0]) {
                pad_stick_dead_zone(&p->analog[2], pad_read_buffer[6]);
                pad_stick_dead_zone(&p->analog[3], pad_read_buffer[7]);
                pad_stick_dead_zone(&p->analog[0], pad_read_buffer[4]);
                pad_stick_dead_zone(&p->analog[1], pad_read_buffer[5]);
            } else {
                p->analog[1] = 0;
                p->analog[2] = 0;
                p->analog[3] = 0;
                p->analog[0] = 0;
            }
            if (p->connection[1]) {
                pad_store_word(&p->analog[4], pad_read_buffer[10]);
                pad_store_word(&p->analog[5], pad_read_buffer[11]);
                pad_store_word(&p->analog[6], pad_read_buffer[9]);
                pad_store_word(&p->analog[7], pad_read_buffer[8]);
                pad_store_word(&p->analog[8], pad_read_buffer[12]);
                pad_store_word(&p->analog[9], pad_read_buffer[14]);
                pad_store_word(&p->analog[10], pad_read_buffer[15]);
                pad_store_word(&p->analog[11], pad_read_buffer[13]);
                pad_store_word(&p->analog[12], pad_read_buffer[16]);
                pad_store_word(&p->analog[13], pad_read_buffer[18]);
                pad_store_word(&p->analog[14], pad_read_buffer[17]);
                pad_store_word(&p->analog[15], pad_read_buffer[19]);
            } else {
                pad_store_flag_byte(&p->analog[4], s0 & 0x1000);
                pad_store_flag_byte(&p->analog[5], s0 & 0x4000);
                pad_store_flag_byte(&p->analog[6], s0 & 0x8000);
                pad_store_flag_byte(&p->analog[7], s0 & 0x2000);
                pad_store_flag_byte(&p->analog[8], s0 & 0x10);
                pad_store_flag_byte(&p->analog[9], s0 & 0x40);
                pad_store_flag_byte(&p->analog[10], s0 & 0x80);
                pad_store_flag_byte(&p->analog[11], s0 & 0x20);
                pad_store_flag_byte(&p->analog[12], s0 & 4);
                pad_store_flag_byte(&p->analog[13], s0 & 1);
                pad_store_flag_byte(&p->analog[14], s0 & 8);
                pad_store_flag_byte(&p->analog[15], s0 & 2);
            }
        } else {
            pad_clear_button_state(port);
            s0 = 0;
            pad_clear_analog_state(port);
            if (game_sub_mode != 0 || (update_counter != 0 && update_counter % 30 == 0))
                controller_removed_check();
        }
        p->pressed = s0 & ~p->buttons_last;
        p->released = (~s0 & 0xffff) & ~p->buttons_up_last;
        p->buttons = s0;
        p->buttons_up = ~s0 & 0xffff;
        if (pad_rumble_envelope.state != 7 && pad_rumble_envelope.state != 0)
            rumble_envelope(&pad_rumble_envelope, -1);
        if (p->small_time != 0.0f)
            rumble_small_pulse(port, -0.0001f);
        if (p->large_time != 0.0f)
            rumble_large(port, (int)p->large_level_f, p->large_time, p->large_decay);
        {
            RumbleCue *cue = &rumble_cues[port];

            if (cue->pending)
                pad_set_vibration_large(port, (int)cue->level);
            cue->pending = 0;
            cue->level = 0.0f;
        }
        PAD_STICK_FLOAT(p, 0) = stick_axis_value(p->analog[0]);
        PAD_STICK_FLOAT(p, 1) = stick_axis_value(p->analog[1]);
        PAD_STICK_FLOAT(p, 2) = stick_axis_value(p->analog[2]);
        PAD_STICK_FLOAT(p, 3) = stick_axis_value(p->analog[3]);
    }
}
