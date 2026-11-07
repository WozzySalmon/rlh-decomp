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
/* Cleared by the journal tab's page (open). */
extern int journal_state_flag AT(0x40fecc);
/* Set to 1 while screen 9 is up, 0 after (verified: screen09_enter / exit; reader open). */
extern int menu_screen_up AT(0x2e7560);
/* The level the New Game choice asks for (verified: screen65_input; level.h's level_requested). */

void *menu_object_reset(void *object);        /* 0x175c70: returns the object */
void ingame_menu_input(MenuView *view);       /* 0x16bb68 */
void ingame_menu_input_goals_tab(MenuView *view);   /* 0x16bd78 */
void ingame_menu_input_automap_tab(MenuView *view); /* 0x16bc40 */
void ingame_menu_input_journal_tab(MenuView *view); /* 0x16bcc8 */
void journal_page_input(void);                /* 0x179e40 */
void ingame_menu_draw(MenuView *view);        /* 0x16a4e0 */
int cinematic_mode_get(void);                 /* 0x1d0960 */
void automap_input(void);                     /* 0x1676a0 */
void automap_open_screen(MenuView *view);     /* 0x16bb60 */
void automap_close_reset(void);

#endif
