/* card_menu.h: the memory-card screens' shared state (the save and load
 * lists, screens 39-41, 58-61). Addresses from the disassembly (verified);
 * roles inferred unless noted. */
#ifndef CARD_MENU_H
#define CARD_MENU_H
#include "rlh.h"
#include "save_list.h"
#include "card.h"

/* The save and load lists' cursor, a view of menu_load_state (0x2ef960) for the code the original compiled against a bigger object:
 * the original reaches it with the address built in a register, as for a global bigger than 8 bytes. The extent to the next object
 * (the save buffer at 0x2ef990) is inferred. */
typedef struct CardListState {
    char unknown_00[0x04];
    signed char row;             /* +0x04 the cursor's row in the shown rows (verified: screen39_input) */
    signed char choice;          /* +0x05 the Yes / No choice of the confirm prompt, 0 or 1 (verified: screen41_input, screen41_draw); screen40_input clears it when an entry is chosen */
    signed char top;             /* +0x06 the first entry shown (verified) */
    char unknown_07[0x29];
} CardListState;
extern CardListState card_list AT(0x2ef960);
/* The buffer a save is loaded into (0x1f400 bytes from 0x2ef990; screen58_input clears it and hands it to the card object's load entry; extent verified from the memset, role inferred). */
extern char card_load_buffer[0x1f400] AT(0x2ef990);

/* The eight list entries' text, 39 bytes each (verified: card_build_save_slot_list fills the table, screen39_draw prints entry i at 0x41e0a8 + i * 39). */
extern char card_list_text[8][39] AT_ABS(0x41e0a8);

void screen39_draw(void);    /* 0x174558 */
void screen39_input(void);   /* 0x1747f0 */
void screen40_draw(void);    /* 0x174a20 */
void screen40_input(void);   /* 0x174c98 */
void screen41_draw(void);    /* 0x174f18 */
void screen41_input(void);   /* 0x175230 */
void screen64_input(void);   /* 0x1759c0 */
void screen59_input(void);   /* 0x175400 */
void screen58_input(void);   /* 0x175538 */
void screen60_input(void);   /* 0x1754e0 */
void screen61_input(void);   /* 0x175760 */
void card_build_save_slot_list(void);   /* 0x174220 */
#endif
