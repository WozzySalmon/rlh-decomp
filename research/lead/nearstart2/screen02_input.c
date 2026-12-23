/* screen02_input 0x170020: the options list's input. In a level (game_state nonzero) it holds sub-mode 2. D-pad up/down/left/right (0x1000, 0x4000, 0x8000, 0x2000) move the row cursor (rows 0-5 as two columns of three, 6 on its own; sound 0x158); before level 0xb rows 0 and 2 are skipped to row 1. 0x810 closes the list (resume sound, pop, sound 0x15a, and in a level start a tint). Cross (0x40) acts on the row: 0 push screen 0x30 (only in a level), 1 and 2 push screens 0x27 / 0x28 then 0x3e, 3 screen 6, 4 and 5 fade the slider colour then push screens 4 / 3, 6 screen 5; any other row pops (verified; names of rows inferred).
 * The row and its top are read through a MenuBlock pointer, as the original has it: the block's
 * address built once and the bytes at displacements 4 and 6 (verified: the words; screen65_input).
 * black_tint is this file's own small data: the original reaches [0] gp-relative and [1..3] with a
 * built address (verified: screen39_input matches only with this definition; screen.h names it).
 * The slider fade is written out in both cases that use it: as an inline function the compiler
 * keeps -1.0f out of the second call's register ($f20), where the original has it once and copies
 * it to $f12 for both calls (verified: the words). */
#include "save_list.h"
#include "save.h"

OWN(0x40fc30, unsigned char black_tint[4]);

typedef struct PadPortWide { char unknown_00[0x108]; long pressed; } PadPortWide;   /* port 0's +0x108 word read as 64 bits (verified: ld) */

#define ROW(m) (*(signed char *)&(m)->bytes[4])
#define TOP(m) (*(signed char *)&(m)->bytes[6])

static inline void skip_rows(MenuBlock *m)
{
    if (game_state < 0xb) {
        if (ROW(m) == 2)
            ROW(m)--;
        if (ROW(m) == 0)
            ROW(m)++;
    }
}

void screen02_input(void)
{
    int next_screen;
    unsigned char colour[4];

    if (game_state != 0)
        game_sub_mode = 2;
    if (pad_ports[0].word_108 & 0x1000) {
        MenuBlock *m = &menu_block;

        ROW(m) = ROW(m) + 1;
        if (ROW(m) == 3)
            ROW(m) = 0;
        if (ROW(m) == 6)
            ROW(m) = 3;
        skip_rows(m);
        ui_sound_play(0x158);
    }
    if (pad_ports[0].word_108 & 0x4000) {
        MenuBlock *m = &menu_block;

        ROW(m) = ROW(m) - 1;
        if (ROW(m) == 2)
            ROW(m) = 5;
        if (ROW(m) == -1)
            ROW(m) = 2;
        skip_rows(m);
        ui_sound_play(0x158);
    }
    if (pad_ports[0].word_108 & 0x8000) {
        MenuBlock *m = &menu_block;

        if (ROW(m) == 6)
            ROW(m) = 0;
        else
            ROW(m) = ROW(m) - 3;
        {
            MenuBlock *n = &menu_block;

            if (ROW(n) < 0)
                ROW(n) = ROW(n) + 6;
            skip_rows(n);
        }
        ui_sound_play(0x158);
    }
    if (pad_ports[0].word_108 & 0x2000) {
        MenuBlock *m = &menu_block;

        if (ROW(m) == 6)
            ROW(m) = 0;
        else
            ROW(m) = ROW(m) + 3;
        {
            MenuBlock *n = &menu_block;

            if (ROW(n) >= 6)
                ROW(n) = ROW(n) - 6;
            skip_rows(n);
        }
        ui_sound_play(0x158);
    }
    if (((PadPortWide *)pad_ports)->pressed & 0x810) {
        game_sub_mode = 0;
        sound_resume_all(1);
        screen_pop();
        ui_sound_play(0x15a);
        if (game_state != 0)
            game_over_set_state(black_tint[0], black_tint[1], black_tint[2], 10, black_tint[3], 1, 0);
    }
    if (!(pad_ports[0].word_108 & 0x40))
        return;
    {
        MenuBlock *m = &menu_block;

        switch (ROW(m)) {
        case 0:
            if (game_state == 0)
                goto done;
            next_screen = 0x30;
            goto enter;
        case 1:
            m = &menu_block;
            TOP(m) = 0;
            ROW(m) = 0;
            screen_push(0x27);
            asm volatile("" ::: "memory");
            next_screen = 0x3e;
            goto enter;
        case 2:
            m = &menu_block;
            TOP(m) = 0;
            ROW(m) = 0;
            screen_push(0x28);
            next_screen = 0x3e;
            goto enter;
        case 3:
            next_screen = 6;
            goto enter;
        case 4: {
            float amount = -1.0f;

            memcpy(colour, slider_tick_colour_dim, 4);
            hud_lerp_colour(amount, colour, colour, 0x16d, 0, 1, 0);
            colour[3] = 0x40;
            hud_lerp_colour(amount, colour, colour, 0x16e, 0, 1, 0);
            next_screen = 4;
            goto enter;
        }
        case 5: {
            float amount = -1.0f;

            memcpy(colour, slider_tick_colour_dim, 4);
            hud_lerp_colour(amount, colour, colour, 0x16d, 0, 1, 0);
            colour[3] = 0x40;
            hud_lerp_colour(amount, colour, colour, 0x16e, 0, 1, 0);
            next_screen = 3;
            m = &menu_block;
            ROW(m) = 0;
        }
        enter:
            screen_push_enter(next_screen, 1);
            break;
        case 6:
            m = &menu_block;
            TOP(m) = 0;
            ROW(m) = 0;
            screen_push_enter(5, 1);
            goto done;
        default:
            game_sub_mode = 0;
            sound_resume_all(0);
            screen_pop();
            goto done;
        }
    }
done:
    ui_sound_play(0x15a);
}
