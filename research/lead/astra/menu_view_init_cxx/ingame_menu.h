/* ingame_menu.h: the in-game menu's screen (screen 9) and its tabs: input
 * dispatch by page, the cheat-code entry it runs, and the front end's new
 * game choice (screen 65). Addresses from the disassembly (verified);
 * meanings inferred. */
#ifndef INGAME_MENU_H
#define INGAME_MENU_H
#include "rlh.h"
#include "screen.h"
#include "cheat.h"
#include "inventory_menu.h"
#include "automap.h"

/* The cheat-code entry the menu runs every update; made on first use (verified). */
extern CheatInput *menu_cheat AT(0x4102f4);
/* Nonzero until a cinematic ends: screen09_input waits on it (inferred). */
extern int menu_wait_cinematic AT(0x40fce4);
/* A goal was given and not looked at yet (inferred: script_run_actions sets it with the goal's bit, the journal tab's
 * page clears it, hud_panel_draw reads it). A bool (inferred: a type of its own is what orders the store). */
extern Bool journal_state_flag AT(0x40fecc);
/* Set to 1 while screen 9 is up, 0 after (verified: screen09_enter / exit; reader open). */
extern int menu_screen_up AT_ABS(0x2e7560);
/* The level the New Game choice asks for (verified: screen65_input; level.h's level_requested). */

void *menu_object_reset(void *object);        /* 0x175c70: returns the object */
/* Inferred from the offsets, types and starting values in menu_view_init.
 * In particular group is an enum, clip is 167 and mode is ANIM_LOOP_FLAG. */
#ifdef MENU_CONSTRUCTORS
struct MenuViewState : AnimState { MenuViewState(); };
/* Inferred from hud_object's range of 110 models at 0x2e1bc0, ending at
 * hud_reticle_matrix. No address survives in the empty loop (verified). */
struct HudModel : MenuModel { HudModel() {} };
extern HudModel hud_models[110] AT(0x2e1bc0);
#else
typedef AnimState MenuViewState;
#endif
extern MenuViewState menu_view_state AT(0x2e1b30);
void menu_view_init(void);                    /* 0x175a60 */
struct Actor *ingame_menu_mode(void);          /* 0x175e30: returns menu_weapon (the export's name is a guess) */
void ingame_menu_input(MenuView *view);       /* 0x16bb68 */
void ingame_menu_input_goals_tab(MenuView *view);   /* 0x16bd78 */
void ingame_menu_models_init(MenuView *view);   /* 0x16b4b0 */
void ingame_menu_nothing(MenuView *view) AT_FN(0x16b6f8);   /* an empty routine (jr ra; nop) the range of ingame_menu_models_init ends with; screen09_cb6 calls it with the view (verified from the words; written in ingame_menu_models_init.c) */
void ingame_menu_text_init(MenuView *view);   /* 0x16b700 */
void screen09_cb6(void);   /* 0x16a428 */
void screen09_cb7(void);   /* 0x16a418 */
void screen12_cb4(void);   /* 0x179f08: ends screen09_cb6 (a jump); sets the ready flag at 0x30fd3c (the port's notes, inferred) */
void screen17_draw(void);   /* 0x16bf48 */
void screen19_draw(void);   /* 0x16bf70 */
void screen19_input(void);   /* 0x16bf78 */
void screen19_enter(void);   /* 0x16c048 */
void screen20_draw(void);   /* 0x16c008 */
void screen20_input(void);   /* 0x16c010 */
void screen20_enter(void);   /* 0x16c098 */
void ingame_menu_input_automap_tab(MenuView *view); /* 0x16bc40 */
void ingame_menu_input_journal_tab(MenuView *view); /* 0x16bcc8 */
void ingame_menu_draw(MenuView *view);        /* 0x16a4e0 */
void automap_open_screen(MenuView *view);     /* 0x16bb60 */
void ingame_menu_tabs_draw(MenuView *view);   /* 0x16a638 */
void automap_page_draw(MenuView *view);       /* 0x16a858 */
void ingame_menu_combine_tab_draw(MenuView *view);   /* 0x16a9a0 */
void ingame_menu_items_tab_draw(MenuView *view);     /* 0x16ab98 */
void ingame_menu_weapons_tab_draw(MenuView *view);   /* 0x16ad18 */
void ingame_menu_journal_tab_draw(MenuView *view);   /* 0x16ae98 */
void ingame_menu_goals_tab_draw(MenuView *view);     /* 0x16b0e8 */
void inv_quick_slots_draw(MenuView *view);           /* 0x16b338 */
void screen09_draw(void);                            /* 0x16be28 */
void screen18_draw(void);                            /* 0x16bf60 */

#endif
