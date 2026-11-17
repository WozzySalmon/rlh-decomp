/* special_fx_table_find 0x1c2ab0: byte for byte the original's (match_check.py: MATCH, 2026-11-17, guarded do/while with an explicit increment on the payload mismatch branch and the index zeroed before the slot).
 * Looks through the special-effect table for the first entry with this key (*key) and kind (and, for kinds 2 and 5, whose first payload word is the parameter), takes a free instance slot (special_fx_free_slot), copies the entry into its data and returns that, or 0 when nothing matched (verified from the words).
 * The two registers are pinned: unpinned, GCC gives the slot t2, the table base t0 and the index t1 (the original: slot t0, base t1, index t2), and pinning one only moves the other two; nothing else moved them (verified against the disassembly of both builds). Neither pinned value is live across the special_fx_free_slot call: the entry pointer is in s0 there.
 * The count guard and the do/while keep the loop test at the bottom; the payload test's `i++` gives its branch the
 * same increment in the delay slot as the other two tests. The index is cleared before the slot so the two
 * independent zeroings come out in the original's order. */
#include "special_fx.h"

OWN(0x410544, int special_fx_table_count);   /* entries in special_fx_table (verified: special_fx_table_load adds one per entry) */

SpecialFxEntry *special_fx_table_find(int *key, int kind, int parameter)
{
    register SpecialFxEntry *found asm("$8");
    register int i asm("$10");

    i = 0;
    found = 0;

    if (special_fx_table_count > 0) {
        do {
            SpecialFxEntry *entry = &special_fx_table[i];

            if (entry->key == *key && special_fx_table[i].kind == kind) {
                if (kind == 2 || kind == 5) {
                    if (parameter != special_fx_table[i].payload.word[0]) {
                        i++;
                        continue;
                    }
                }
                found = special_fx_free_slot();
                *found = *entry;
                break;
            }
            i++;
        } while (i < special_fx_table_count);
    }
    return found;
}
