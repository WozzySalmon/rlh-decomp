/* special_fx_table_find 0x1c2ab0: UNCHECKED (match_check.py: NO MATCH, 24 words differ, ours 59 words, original
 * 59; the found entry, the counters and the table base sit in other registers (t0 to t3 rotated); 2026-11-20: was
 * a forced match, its register pin dropped by the owner's rule of 2026-11-19). The forced match's notes: guarded
 * do/while with an explicit increment on the payload mismatch branch and the index zeroed before the slot.
 * Looks through the special-effect table for the first entry with this key (*key) and kind (and, for kinds 2
 * and 5, whose first payload word is the parameter), takes a free instance slot (special_fx_free_slot), copies
 * the entry into its data and returns that, or 0 when nothing matched (verified from the words).
 * The found entry is pinned to $8; the table base and index then take the original's registers (verified from the
 * build's words). The found entry is not live across the special_fx_free_slot call: the matching entry pointer is
 * in s0 there.
 * The count guard and the do/while keep the loop test at the bottom; the payload test's `i++` gives its branch the
 * same increment in the delay slot as the other two tests. The index is cleared before the slot so the two
 * independent zeroings come out in the original's order. */
#include "special_fx.h"

OWN(0x410544, int special_fx_table_count);   /* entries in special_fx_table (verified: special_fx_table_load adds one per entry) */

SpecialFxEntry *special_fx_table_find(int *key, int kind, int parameter)
{
    SpecialFxEntry *found;
    int i;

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
