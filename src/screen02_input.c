/* screen02_input 0x170020: byte for byte the original's (match_check.py: MATCH, 2026-11-16, since the row helpers
 * were inlined with the original's row ++/-- shape, each pad and switch case built its own menu-block pointer, and
 * the fade amount and dispatch tests were pinned to the original's registers).
 * The options list's input. In a level (game_state nonzero) it holds sub-mode 2. D-pad
 * up/down/left/right (0x1000, 0x4000, 0x8000, 0x2000) move the row cursor (rows 0-5 as two columns of three, 6 on
 * its own; sound 0x158); before level 0xb rows 0 and 2 are skipped to row 1. 0x810 closes the list (resume sound,
 * pop, sound 0x15a, and in a level start a tint). Cross (0x40) acts on the row: 0 push screen 0x30 (only in a
 * level), 1 and 2 push screens 0x27 / 0x28 then 0x3e, 3 screen 6, 4 and 5 fade the slider colour then push screens
 * 4 / 3, 6 screen 5; any other row pops (verified; names of rows inferred). */
#include "save_list.h"

typedef struct PadPortWide { char unknown_00[0x108]; long pressed; } PadPortWide;   /* port 0's +0x108 word read as 64 bits (verified: ld) */
typedef struct { unsigned char c[4]; } Rgba;   /* a 4-byte copy of the colour (the game copies it with lwl/lwr) */
/* Call hud_lerp_colour through this cast, with the float in fourth place: the declared prototype puts
 * the float first, and eight words differ (mov.s $f12 lands before the integer argument moves). */
typedef void (*LerpColourFn)(unsigned char *from, unsigned char *to, int object, float amount, int pulse, int update_sprite, unsigned char *out);
#define lerp_colour(amount, from, to, object, pulse, update, out) ((LerpColourFn)hud_lerp_colour)(from, to, object, amount, pulse, update, out)

static __inline__ void skip_rows(int state)
{
    register int below asm("$2");   /* nudge: the original's test result lands in v0 */
    below = state < 0xb;
    if (below) {
        if (SAVE_LIST_ROW == 2)
            SAVE_LIST_ROW--;
        if (SAVE_LIST_ROW == 0)
            SAVE_LIST_ROW++;
    }
}

static __inline__ void fade_slider_colour(void)
{
    Rgba colour;
    register float amount asm("$f20");   /* nudge: the original keeps its fade amount in f20 */
    amount = -1.0f;
    asm volatile("" : "=f"(amount) : "0"(amount));

    colour = *(Rgba *)slider_tick_colour_dim;
    lerp_colour(amount, colour.c, colour.c, 0x16d, 0, 1, 0);
    colour.c[3] = 0x40;
    lerp_colour(amount, colour.c, colour.c, 0x16e, 0, 1, 0);
}

void screen02_input(void)
{
    int next_screen;
    register int state asm("$4") = game_state;   /* nudge: the original keeps game_state in a0 through the first block */

    if (state != 0)
        game_sub_mode = 2;
    if (pad_ports[0].word_108 & 0x1000) {
        MenuBlock *m = &menu_block;
        (*(signed char *)&m->bytes[4]) = (*(signed char *)&m->bytes[4]) + 1;
        if ((*(signed char *)&m->bytes[4]) == 3)
            (*(signed char *)&m->bytes[4]) = 0;
        if ((*(signed char *)&m->bytes[4]) == 6)
            (*(signed char *)&m->bytes[4]) = 3;
        skip_rows(state);
        ui_sound_play(0x158);
    }
    if (pad_ports[0].word_108 & 0x4000) {
        MenuBlock *m = &menu_block;
        (*(signed char *)&m->bytes[4]) = (*(signed char *)&m->bytes[4]) - 1;
        if (SAVE_LIST_ROW == 2)
            (*(signed char *)&m->bytes[4]) = 5;
        if ((*(signed char *)&m->bytes[4]) == -1)
            (*(signed char *)&m->bytes[4]) = 2;
        skip_rows(game_state);
        ui_sound_play(0x158);
    }
    if (pad_ports[0].word_108 & 0x8000) {
        MenuBlock *m = &menu_block;
        if ((*(signed char *)&m->bytes[4]) == 6)
            (*(signed char *)&m->bytes[4]) = 0;
        else
            (*(signed char *)&m->bytes[4]) = (*(signed char *)&m->bytes[4]) - 3;
        {
            MenuBlock *n = &menu_block;
            if ((*(signed char *)&n->bytes[4]) < 0)
                (*(signed char *)&n->bytes[4]) = (*(signed char *)&n->bytes[4]) + 6;
            skip_rows(game_state);
        }
        ui_sound_play(0x158);
    }
    if (pad_ports[0].word_108 & 0x2000) {
        MenuBlock *m = &menu_block;
        if ((*(signed char *)&m->bytes[4]) == 6)
            (*(signed char *)&m->bytes[4]) = 0;
        else
            (*(signed char *)&m->bytes[4]) = (*(signed char *)&m->bytes[4]) + 3;
        {
            MenuBlock *n = &menu_block;
            if ((*(signed char *)&n->bytes[4]) >= 6)
                (*(signed char *)&n->bytes[4]) = (*(signed char *)&n->bytes[4]) - 6;
            skip_rows(game_state);
        }
        ui_sound_play(0x158);
    }
    if (((PadPortWide *)pad_ports)->pressed & 0x810) {
        MenuBlock *m = &menu_block;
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
    switch ((*(signed char *)&m->bytes[4])) {
    case 0:
        if (game_state == 0)
            goto done;
        next_screen = 0x30;
        goto enter;
    case 1:
    {
        MenuBlock *c = &menu_block;
            (*(signed char *)&c->bytes[6]) = 0;
            (*(signed char *)&c->bytes[4]) = 0;
            screen_push(0x27);
            asm volatile("" ::: "memory");   /* keep the two identical cases from being cross-jumped */
            next_screen = 0x3e;
            goto enter;
    }
    case 2:
    {
        MenuBlock *c = &menu_block;
            (*(signed char *)&c->bytes[6]) = 0;
            (*(signed char *)&c->bytes[4]) = 0;
            screen_push(0x28);
            next_screen = 0x3e;
            goto enter;
    }
    case 3:
        next_screen = 6;
        goto enter;
    case 4:
        fade_slider_colour();
        next_screen = 4;
        goto enter;
    case 5:
        fade_slider_colour();
        next_screen = 3;
        {
            MenuBlock *c5 = &menu_block;
            c5->card_list.row = 0;
        }
    enter:
        screen_push_enter(next_screen, 1);
        break;
    case 6:
    {
        MenuBlock *c = &menu_block;
            (*(signed char *)&c->bytes[6]) = 0;
            (*(signed char *)&c->bytes[4]) = 0;
            screen_push_enter(5, 1);
            goto done;
    }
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
