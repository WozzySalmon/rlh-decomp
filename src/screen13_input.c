/* screen13_input 0x168de8: the CCT menu's input. Cross acts on the row (0 and 2 toggle their trigger flag and close, 1 asks the robot's declaration for its actor once and sends it message 0x29, 3 just closes), sound 0xc4; Down and Up step to the next valid row, sound 0xc6. */
#include "cct.h"
#include "screen.h"
#include "actor_update.h"

static void toggle_and_close(int flag)
{
    if (flag == TRIGGER_ALWAYS || flag == TRIGGER_NEVER)
        return;
    if (trigger_get(flag))
        trigger_set(flag, 0);
    else
        trigger_set(flag, 1);
    screen_pop();
}

void screen13_input(void)
{
    if (pad_pressed & 0x40) {
        switch (cct_screen.slot) {
        case 1:
            if (cct_screen.actor_decl != -1) {
                Actor *robot;
                int cached;

                ui_sound_play(0xc4);
                robot = *cct_screen.robot;
                cached = (int)robot;
                if (robot == 0) {
                    robot = actor_by_decl_index(cct_screen.actor_decl);
                    if (robot)
                        actor_send_message(robot, 0, 0x29, (int)&cached, 0);
                    *cct_screen.robot = (Actor *)cached;
                    robot = (Actor *)cached;
                    if (robot == 0) {
                        screen_pop();
                        break;
                    }
                }
                actor_send_message(robot, controlled_actor, 0x29, (int)cct_screen.cct, 0);
                screen_pop();
            }
            break;
        case 0:
            ui_sound_play(0xc4);
            toggle_and_close(cct_screen.flag_a);
            break;
        case 2:
            ui_sound_play(0xc4);
            toggle_and_close(cct_screen.flag_b);
            break;
        case 3:
            screen_pop();
            ui_sound_play(0xc4);
            break;
        }
    }
    cct_menu_flags();
    if (pad_pressed & 0x4000) {
        cct_screen.slot = cct_next_valid_slot();
        ui_sound_play(0xc6);
    }
    if (pad_pressed & 0x1000) {
        cct_screen.slot = cct_previous_valid_slot();
        ui_sound_play(0xc6);
    }
}
