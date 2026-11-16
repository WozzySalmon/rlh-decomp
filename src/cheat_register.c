/* cheat_register 0x1ad338: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since the entry
 * pointer is a local carried through the ten copies and reloaded from menu_cheat only after a store (the not-added
 * path jumps past the reload), the table base is set after the first entry check, and an empty memory-barrier asm
 * keeps the entry store before the count store).
 * Makes the cheat entry (menu_cheat) on first use and appends the ten cheats of cheat_table to its list, each through the same inlined sequence:
 * make the entry if it is missing, and if fewer than ten are registered, store the cheat's pointer at entries[count] and count + 1 (verified from the words;
 * the parameter is passed by game_init but never read, verified). The registered count at +0x64 is read by offset (cheat.h: CHEAT_ENTRY_COUNT). */
#include "cheat.h"
#include "ingame_menu.h"
#include "screen.h"

/* Adds one cheat to the cheat entry's list, making the entry on first use (verified: the same ten-times-repeated sequence in the words). */
#define MAKE_ENTRY                                                  \
    if (c == 0) {                                                   \
        c = menu_object_reset(game_alloc(0x68));                    \
        menu_cheat = c;                                             \
    }
#define ADD_CHEAT(k)                                                \
    MAKE_ENTRY                                                      \
    e = &table[k];                                                  \
    n = CHEAT_ENTRY_COUNT(c);                                       \
    if (n < 10) {                                                   \
        c->entries[n] = e;                                          \
        n++;                                                        \
        asm volatile("" ::: "memory"); /* nudge: keeps the entry store before the count store, as the original orders them */ \
        CHEAT_ENTRY_COUNT(c) = n;                                   \
        c = menu_cheat;                                             \
    }

void cheat_register(CheatInput *unused)
{
    CheatEntry *table;
    CheatEntry *e;
    int n;
    CheatInput *c; /* the cheat entry: held across the ten copies, and reloaded from menu_cheat after each store (verified: the not-added path jumps past the reload) */
    c = menu_cheat;
    MAKE_ENTRY
    table = cheat_table;
    if (CHEAT_ENTRY_COUNT(c) < 10) {
        c->entries[CHEAT_ENTRY_COUNT(c)++] = &table[0];
        c = menu_cheat;
    }
    ADD_CHEAT(1);
    ADD_CHEAT(2);
    ADD_CHEAT(3);
    ADD_CHEAT(4);
    ADD_CHEAT(5);
    ADD_CHEAT(6);
    ADD_CHEAT(7);
    ADD_CHEAT(8);
    ADD_CHEAT(9);
}
