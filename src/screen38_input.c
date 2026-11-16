/* screen38_input 0x17b530: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Steps menu model 0x143; when its clip has stopped playing, pops the screen and calls the message box's
 * completion callback (message_box.fifth, 0x41e610) if set (verified from the words; the callback role inferred).
 */
#include "screen.h"
#include "message_box.h"

void screen38_input(void)
{
    menu_models_update(0x143, 0x143);
    if (menu_model(0x143)->anim.playing == 0) {
        screen_pop();
        if (message_box.fifth)
            ((void (*)(void))message_box.fifth)();
    }
}
