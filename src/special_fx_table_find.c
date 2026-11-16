/* special_fx_table_find 0x1c2ab0: UNCHECKED (match_check.py: NO MATCH, 2 words differ, ours 59 words, original 59;
 * the loop's two zero-initialisations only: the original clears the index at +0x0c and the freed slot at +0x18
 * (the branch's delay slot), ours the slot first and the index in the delay slot - the same two words in the other
 * order).
 * Looks through the special-effect table for the first entry with this key (*key) and kind (and, for kinds 2 and 5, whose first payload word is the parameter), takes a free instance slot (special_fx_free_slot), copies the entry into its data and returns that, or 0 when nothing matched (verified from the words).
 * The two registers are pinned: unpinned, GCC gives the slot t2, the table base t0 and the index t1 (the original: slot t0, base t1, index t2), and pinning one only moves the other two; nothing else moved them (verified against the disassembly of both builds). Neither pinned value is live across the special_fx_free_slot call: the entry pointer is in s0 there. */
#include "special_fx.h"

OWN(0x410544, int special_fx_table_count);   /* entries in special_fx_table (verified: special_fx_table_load adds one per entry) */

SpecialFxEntry *special_fx_table_find(int *key, int kind, int parameter)
{
    register SpecialFxEntry *found asm("$8");
    register int i asm("$10");

    found = 0;

    for (i = 0; i < special_fx_table_count; i++) {
        SpecialFxEntry *entry = &special_fx_table[i];

        if (entry->key == *key && special_fx_table[i].kind == kind) {
            if (kind == 2 || kind == 5) {
                if (parameter != special_fx_table[i].payload.word[0])
                    continue;
            }
            found = special_fx_free_slot();
            *found = *entry;
            break;
        }
    }
    return found;
}
