/* frontend_draw 0x16fef0: byte for byte the original's (match_check.py: MATCH, 2026-11-21, since gs_reg_set is
 * declared returning its 0 or 1: declared void, the table address and the scaled index swapped v0 and v1, 8 words
 * off). 2026-11-20: was a forced match, its two register pins dropped by the owner's rule of 2026-11-19. The forced match's notes: the two screen_top/boss_bar_actor reads are gp-
 * relative OWN globals pinned to v1, and screen_tint_draw is called with no argument.
 * The front end's draw after the HUD: in sub-mode 5 the "insert movie here" placeholder, a debug string
 * formatted into a stack buffer and never shown, the checkpoint notice, the held tint and the fading tint, then the top screen's
 * own draw with dithering off, and the boss bar when one is set (verified from the disassembly). */
#include "ui_draw.h"
#include "script_actions.h"
#include "player.h"
#include "creature.h"
#include "container.h"
#include "system.h"

OWN(0x40fc80, int screen_top);
OWN(0x40fd94, Actor *boss_bar_actor);

void frontend_draw(void)
{
    char buffer[256];
    ScreenEntry *entry;
    int top;
    Actor *boss;

    if (game_sub_mode == 5)
        text_draw_menu_string(insert_movie_text, 10, 350, 0);
    sprintf(buffer, angle_debug_format, (double)player_turn_heading);
    if (checkpoint_timer != 0)
        checkpoint_notice_draw();
    if (fade_level() != 0)
        screen_tint_hold_draw();
    if (fade_active() != 0)
        /* the original passes no argument (screen_tint_draw ignores its a0): called through a no-argument type until its header says so (verified: the beq's delay slot) */
        ((void (*)(void))screen_tint_draw)();
    gs_reg_set(1, 0);
    top = screen_top;
    entry = screen_table[top];
    if (entry->draw != 0)
        entry->draw();
    gs_reg_set(1, 1);
    boss = boss_bar_actor;
    if (boss != 0)
        hud_boss_bar_draw();
}
