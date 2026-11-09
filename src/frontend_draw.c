/* frontend_draw 0x16fef0: the front end's draw after the HUD: in sub-mode 5 the "insert movie here" placeholder, a debug string
 * formatted into a stack buffer and never shown, the checkpoint notice, the held tint and the fading tint, then the top screen's
 * own draw with dithering off, and the boss bar when one is set (verified from the disassembly). */
#include "ui_draw.h"
#include "script_actions.h"
#include "player.h"
#include "creature.h"
#include "container.h"
#include "system.h"

void frontend_draw(void)
{
    char buffer[256];

    if (game_sub_mode == 5)
        text_draw_menu_string(insert_movie_text, 10, 350, 0);
    sprintf(buffer, angle_debug_format, (double)player_turn_heading);
    if (checkpoint_timer != 0)
        checkpoint_notice_draw();
    if (fade_level() != 0)
        screen_tint_hold_draw();
    if (fade_active() != 0)
        screen_tint_draw(1);
    gs_reg_set(1, 0);
    if (screen_table[screen_top]->draw != 0)
        screen_table[screen_top]->draw();
    gs_reg_set(1, 1);
    if (boss_bar_actor != 0)
        hud_boss_bar_draw();
}
