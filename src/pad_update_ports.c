/* pad_update_ports 0x1ab9c8: byte for byte the original's (match_check.py: MATCH, 2026-12-24, since it reaches the
 * port as (pad_ports + port)-> throughout, the mapped buttons are declared in each block, and rumble_small_pulse has
 * a third argument).
 * The per-frame pad update. For each enabled port: a failed request clears its state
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

/* the port being updated */
#define PORT (pad_ports + port)

/* The sticks as -1..1, with the dead zone taken out. */
static __inline__ void pad_stick_floats(PadPort *p)
{
    PAD_STICK_FLOAT(p, 0) = stick_axis_value(p->analog[0]);
    PAD_STICK_FLOAT(p, 1) = stick_axis_value(p->analog[1]);
    PAD_STICK_FLOAT(p, 2) = stick_axis_value(p->analog[2]);
    PAD_STICK_FLOAT(p, 3) = stick_axis_value(p->analog[3]);
}

void pad_update_ports(void)
{
    int port;
    unsigned int buttons;
    int up;                       /* the buttons not held */

    for (port = 0; port < 2; port++) {
        if (PORT->disabled)
            continue;
        if (!pad_wait_request_done(port)) {
            pad_clear_button_state(port);
            pad_clear_analog_state(port);
            pad_failed_reads++;
            if (pad_failed_reads >= 16) {
                debug_printf("***CONTROLLER SHUTDOWN & RE-INIT***\n");
                scePadPortClose(port, 0);
                if (scePadPortOpen(port, 0, PORT) != 1) {
                    debug_printf("Failed to open port %d\n", port);
                    PORT->disabled = 1;
                } else {
                    PORT->disabled = 0;
                }
                pad_failed_reads = 0;
            }
        } else if (pad_status(port) == 1) {
            PORT->buttons_last = PORT->buttons;
            PORT->buttons_up_last = PORT->buttons_up;
            if (scePadRead(port, 0, pad_read_buffer) > 0) {
                buttons = ((pad_read_buffer[2] << 8) | pad_read_buffer[3]) ^ 0xffff;
                if (PORT->connection[3] == 5) {
                    unsigned int mapped = buttons & 0xff61;

                    if (buttons & 2)
                        mapped |= 4;
                    if (buttons & 4)
                        mapped |= 0x80;
                    if (buttons & 8)
                        mapped |= 0x10;
                    if (buttons & 0x10)
                        mapped |= 8;
                    if (buttons & 0x80)
                        mapped |= 2;
                    buttons = mapped;
                } else if (PORT->connection[3] == 2) {
                    unsigned char right_y = pad_read_buffer[7];
                    unsigned char left_y = pad_read_buffer[5];
                    unsigned int mapped = buttons & 0xff93;

                    if (buttons & 0x20)
                        mapped |= 0x40;
                    pad_read_buffer[7] = left_y;
                    pad_read_buffer[5] = right_y;
                    if (buttons & 8)
                        mapped |= 4;
                    buttons = mapped;
                }
                if (PORT->connection[0]) {
                    pad_stick_dead_zone(&PORT->analog[2], pad_read_buffer[6]);
                    pad_stick_dead_zone(&PORT->analog[3], pad_read_buffer[7]);
                    pad_stick_dead_zone(&PORT->analog[0], pad_read_buffer[4]);
                    pad_stick_dead_zone(&PORT->analog[1], pad_read_buffer[5]);
                } else {
                    PORT->analog[2] = 0;
                    PORT->analog[3] = 0;
                    PORT->analog[0] = 0;
                    PORT->analog[1] = 0;
                }
                if (PORT->connection[1]) {
                    pad_store_word(&PORT->analog[4], pad_read_buffer[10]);
                    pad_store_word(&PORT->analog[5], pad_read_buffer[11]);
                    pad_store_word(&PORT->analog[6], pad_read_buffer[9]);
                    pad_store_word(&PORT->analog[7], pad_read_buffer[8]);
                    pad_store_word(&PORT->analog[8], pad_read_buffer[12]);
                    pad_store_word(&PORT->analog[9], pad_read_buffer[14]);
                    pad_store_word(&PORT->analog[10], pad_read_buffer[15]);
                    pad_store_word(&PORT->analog[11], pad_read_buffer[13]);
                    pad_store_word(&PORT->analog[12], pad_read_buffer[16]);
                    pad_store_word(&PORT->analog[13], pad_read_buffer[18]);
                    pad_store_word(&PORT->analog[14], pad_read_buffer[17]);
                    pad_store_word(&PORT->analog[15], pad_read_buffer[19]);
                } else {
                    pad_store_flag_byte(&PORT->analog[4], buttons & 0x1000);
                    pad_store_flag_byte(&PORT->analog[5], buttons & 0x4000);
                    pad_store_flag_byte(&PORT->analog[6], buttons & 0x8000);
                    pad_store_flag_byte(&PORT->analog[7], buttons & 0x2000);
                    pad_store_flag_byte(&PORT->analog[8], buttons & 0x10);
                    pad_store_flag_byte(&PORT->analog[9], buttons & 0x40);
                    pad_store_flag_byte(&PORT->analog[10], buttons & 0x80);
                    pad_store_flag_byte(&PORT->analog[11], buttons & 0x20);
                    pad_store_flag_byte(&PORT->analog[12], buttons & 4);
                    pad_store_flag_byte(&PORT->analog[13], buttons & 1);
                    pad_store_flag_byte(&PORT->analog[14], buttons & 8);
                    pad_store_flag_byte(&PORT->analog[15], buttons & 2);
                }
            } else {
                buttons = 0;
                pad_clear_button_state(port);
                pad_clear_analog_state(port);
                if (game_sub_mode != 0 || (update_counter != 0 && update_counter % 30 == 0))
                    screen63_input();
            }
            up = ~buttons & 0xffff;
            PORT->pressed = buttons & ~PORT->buttons_last;
            PORT->released = up & ~PORT->buttons_up_last;
            PORT->buttons = buttons;
            PORT->buttons_up = up;

            if (pad_rumble_envelope.state != 7 && pad_rumble_envelope.state != 0)
                rumble_envelope(&pad_rumble_envelope, -1);
            if (PORT->small_time != 0.0f)
                rumble_small_pulse(port, -0.0001f, PORT->small_time == 0.0f);
            if (PORT->large_time != 0.0f)
                rumble_large(port, (int)PORT->large_level_f, PORT->large_time, PORT->large_decay);
            if (rumble_cues[port].pending)
                pad_set_vibration_large(port, (int)rumble_cues[port].level);
            rumble_cues[port].pending = 0;
            rumble_cues[port].level = 0.0f;
            pad_stick_floats(PORT);
        } else {
            pad_clear_button_state(port);
            pad_clear_analog_state(port);
            if (game_sub_mode != 0 || (update_counter != 0 && update_counter % 30 == 0))
                screen63_input();
        }
    }
}
