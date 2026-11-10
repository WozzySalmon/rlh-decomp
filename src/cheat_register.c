/* cheat_register 0x1ad338: UNCHECKED (match_check.py: NO MATCH, 128 words differ, ours 207 words, original 207; every inlined add_cheat copy keeps the menu_cheat pointer (and the fresh object after the alloc) in a1 where the original uses a0, so the count and entry-pointer registers swap with it; the table base's lui is scheduled at function entry here and after the count load in the original).
 * Makes the cheat entry (menu_cheat) on first use and appends the ten cheats of cheat_table to its list, each through the same inlined sequence:
 * make the entry if it is missing, and if fewer than ten are registered, store the cheat's pointer at entries[count] and count + 1 (verified from the words;
 * the parameter is passed by game_init but never read, verified). The registered count at +0x64 is read by offset (cheat.h: CHEAT_ENTRY_COUNT). */
#include "cheat.h"
#include "ingame_menu.h"
#include "screen.h"

/* Adds one cheat to the cheat entry's list, making the entry on first use (verified: the same ten-times-repeated sequence in the words). */
#define ADD_CHEAT(k)                                                \
    if (menu_cheat == 0)                                            \
        menu_cheat = menu_object_reset(game_alloc(0x68));           \
    if (CHEAT_ENTRY_COUNT(menu_cheat) < 10)                         \
        menu_cheat->entries[CHEAT_ENTRY_COUNT(menu_cheat)++] = &table[k];

void cheat_register(CheatInput *unused)
{
    CheatEntry *table = cheat_table;
    ADD_CHEAT(0);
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
