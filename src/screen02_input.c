/* screen02_input 0x170020: the options list's input. In a level (game_state nonzero) it holds sub-mode 2. D-pad
 * up/down/left/right (0x1000, 0x4000, 0x8000, 0x2000) move the row cursor (rows 0-5 as two columns of three, 6 on
 * its own; sound 0x158); before level 0xb rows 0 and 2 are skipped to row 1. 0x810 closes the list (resume sound,
 * pop, sound 0x15a, and in a level start a tint). Cross (0x40) acts on the row: 0 push screen 0x30 (only in a
 * level), 1 and 2 push screens 0x27 / 0x28 then 0x3e, 3 screen 6, 4 and 5 fade the slider colour then push screens
 * 4 / 3, 6 screen 5; any other row pops (verified; names of rows inferred). */
#include "save_list.h"

static void skip_rows(void)
{
    if (game_state < 0xb) {
        if (SAVE_LIST_ROW == 2)
            SAVE_LIST_ROW = 1;
        if (SAVE_LIST_ROW == 0)
            SAVE_LIST_ROW = 1;
    }
}

static void fade_slider_colour(void)
{
    unsigned char colour[4];

    colour[0] = slider_tick_colour_dim[0];
    colour[1] = slider_tick_colour_dim[1];
    colour[2] = slider_tick_colour_dim[2];
    colour[3] = slider_tick_colour_dim[3];
    hud_lerp_colour(-1.0f, colour, colour, 0x16d, 0, 1, 0);
    colour[3] = 0x40;
    hud_lerp_colour(-1.0f, colour, colour, 0x16e, 0, 1, 0);
}

void screen02_input(void)
{
    int next_screen;

    if (game_state != 0)
        game_sub_mode = 2;
    if (pad_pressed & 0x1000) {
        SAVE_LIST_ROW = SAVE_LIST_ROW + 1;
        if (SAVE_LIST_ROW == 3)
            SAVE_LIST_ROW = 0;
        if (SAVE_LIST_ROW == 6)
            SAVE_LIST_ROW = 3;
        skip_rows();
        ui_sound_play(0x158);
    }
    if (pad_pressed & 0x4000) {
        SAVE_LIST_ROW = SAVE_LIST_ROW - 1;
        if (SAVE_LIST_ROW == 2)
            SAVE_LIST_ROW = 5;
        if (SAVE_LIST_ROW == -1)
            SAVE_LIST_ROW = 2;
        skip_rows();
        ui_sound_play(0x158);
    }
    if (pad_pressed & 0x8000) {
        if (SAVE_LIST_ROW == 6)
            SAVE_LIST_ROW = 0;
        else
            SAVE_LIST_ROW = SAVE_LIST_ROW - 3;
        if (SAVE_LIST_ROW < 0)
            SAVE_LIST_ROW = SAVE_LIST_ROW + 6;
        skip_rows();
        ui_sound_play(0x158);
    }
    if (pad_pressed & 0x2000) {
        if (SAVE_LIST_ROW == 6)
            SAVE_LIST_ROW = 0;
        else
            SAVE_LIST_ROW = SAVE_LIST_ROW + 3;
        if (SAVE_LIST_ROW >= 6)
            SAVE_LIST_ROW = SAVE_LIST_ROW - 6;
        skip_rows();
        ui_sound_play(0x158);
    }
    if (pad_pressed & 0x810) {
        game_sub_mode = 0;
        sound_resume_all(1);
        screen_pop();
        ui_sound_play(0x15a);
        if (game_state != 0)
            game_over_set_state(black_tint[0], black_tint[1], black_tint[2], 10, black_tint[3], 1, 0);
    }
    if (!(pad_pressed & 0x40))
        return;
    switch (SAVE_LIST_ROW) {
    case 0:
        if (game_state == 0)
            goto done;
        next_screen = 0x30;
        break;
    case 1:
        SAVE_LIST_ROW = 0;
        SAVE_LIST_TOP = 0;
        screen_push(0x27);
        next_screen = 0x3e;
        break;
    case 2:
        SAVE_LIST_ROW = 0;
        SAVE_LIST_TOP = 0;
        screen_push(0x28);
        next_screen = 0x3e;
        break;
    case 3:
        next_screen = 6;
        break;
    case 4:
        fade_slider_colour();
        next_screen = 4;
        break;
    case 5:
        fade_slider_colour();
        next_screen = 3;
        SAVE_LIST_ROW = 0;
        break;
    case 6:
        SAVE_LIST_ROW = 0;
        SAVE_LIST_TOP = 0;
        screen_push_enter(5, 1);
        goto done;
    default:
        game_sub_mode = 0;
        sound_resume_all(0);
        screen_pop();
        goto done;
    }
    screen_push_enter(next_screen, 1);
done:
    ui_sound_play(0x15a);
}
