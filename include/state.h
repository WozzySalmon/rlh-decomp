/* state.h: the game states (levels and front-end modes) and their table. */
#ifndef STATE_H
#define STATE_H
#include "rlh.h"
#include "gameplay.h"
#include "screen.h"

/* One row (0x28 bytes) of the table of game states, indexed by state
 * number (verified: state_tick, state_can_load). */
typedef struct GameStateRow {
    int id;                      /* +0x00 the state's own number; a row is used only if it equals its index (verified: state_can_load) */
    char *name;                  /* +0x04 the state's name, printed by level_change ("Change to level %s"; verified use) */
    char *file_name;             /* +0x08 the level file, e.g. "lvl/Front_0?.psx"; 0 none (verified use) */
    int journal_chapter;         /* +0x0c the journal list this state's entries go in, 0 to 9 (verified: journal_add_entry) */
    /* +0x10 the two states this level's data persists into, the table's words 4 and 5 (verified use:
     * level_persist_store loads 16(row) and 20(row) and compares them with the requested state; which levels they
     * name is inferred from the port's notes on the ELF table). */
    int neighbours[2];
    void (*enter)(void);         /* +0x18 run by level_load once the level is loaded (verified: lw 24(row), jalr at 0x1b6bfc) */
    void (*tick)(void);          /* +0x1c run every update by state_tick (verified; the export's gamestateNN_cb0) */
    void (*cb1)(void);           /* +0x20 the draw callback, run by state_draw (verified: lw 32(row), jalr at 0x1b6f94) */
    void (*leave)(void);         /* +0x24 run by state_leave before the level is torn down (verified: lw 36(row), jalr at 0x1b6ca0) */
} GameStateRow;
extern GameStateRow game_state_table[] AT(0x2b2580);

/* Counts the updates run by state_tick (verified; role inferred). */
extern int state_frame_counter AT(0x410490);

void letterbox_update(void);                  /* 0x1d0768 */
int pause_poll(void);                         /* 0x172b30: nonzero when the game paused (inferred) */
int ingame_menu_poll(void);                   /* 0x172af0 */
void level_choice(void);                      /* 0x1b68e8 */
void state_draw(void);                        /* 0x1b6f70: runs the current state row's second callback (+0x20) (verified: game_state's row and jalr 32(row)) */
int state_can_load(int state);                /* 0x1b6fa8 */
void gamestate0b_cb0(void);                  /* 0x1b7048: empty */
void gamestate4c_cb2(void);                  /* 0x1b7058: empty */
void gamestate0b_cb3(void);                  /* 0x1b7060: empty */

#endif
