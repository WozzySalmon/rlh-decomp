/* screen13_input 0x168de8: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the pressed word
 * is read as pad_ports[0].pressed (its address built once), the robot cache is a stack Actor* that the message
 * fills through its address, the send is conditional on it under one shared screen_pop, and the row arms are
 * inlined with case 1 first).
 * The CCT menu's input. Cross acts on the row (0 and 2 toggle their trigger flag and close, 1 asks the robot's
 * declaration for its actor once and sends it message 0x29, 3 just closes), sound 0xc4; Down and Up step to the
 * next valid row, sound 0xc6. */
#include "cct.h"
#include "screen.h"
#include "actor_update.h"

void screen13_input(void)
{
    Actor *cached;
    Actor *found;

    if (pad_ports[0].pressed & 0x40) {
        switch (cct_screen.slot) {
        case 1:
            /* -1 (no actor): the original builds the constant as unsigned 0xffffffff, not li -1 */
            if ((unsigned)cct_screen.actor_decl != 0xffffffffu) {
                ui_sound_play(0xc4);
                cached = *cct_screen.robot;
                if (cached == 0) {
                    found = actor_by_decl_index(cct_screen.actor_decl);
                    if (found)
                        actor_send_message(found, 0, 0x29, (int)&cached, 0);
                    *cct_screen.robot = cached;
                }
                if (cached)
                    actor_send_message(cached, controlled_actor, 0x29, (int)cct_screen.cct, 0);
                screen_pop();
            }
            break;
        case 0:
            ui_sound_play(0xc4);
            if (cct_screen.ventilation_flag != TRIGGER_ALWAYS && cct_screen.ventilation_flag != TRIGGER_NEVER) {
                if (trigger_get(cct_screen.ventilation_flag) == 0)
                    trigger_set(cct_screen.ventilation_flag, 1);
                else
                    trigger_set(cct_screen.ventilation_flag, 0);
                screen_pop();
            }
            break;
        case 2:
            ui_sound_play(0xc4);
            if (cct_screen.security_flag != TRIGGER_ALWAYS && cct_screen.security_flag != TRIGGER_NEVER) {
                if (trigger_get(cct_screen.security_flag) == 0)
                    trigger_set(cct_screen.security_flag, 1);
                else
                    trigger_set(cct_screen.security_flag, 0);
                screen_pop();
            }
            break;
        case 3:
            screen_pop();
            ui_sound_play(0xc4);
            break;
        }
    }
    cct_menu_flags();
    if (pad_ports[0].pressed & 0x4000) {
        cct_screen.slot = cct_next_valid_slot();
        ui_sound_play(0xc6);
    }
    if (pad_ports[0].pressed & 0x1000) {
        cct_screen.slot = cct_previous_valid_slot();
        ui_sound_play(0xc6);
    }
}
