/* special_fx_table_find 0x1c2ab0: UNCHECKED (match_check.py: NO MATCH, 16 words differ, ours 59 words, original 59;
 * the found pointer and the table's base sit in each other's registers, t0 and t1; the compiler ranks the base 1.38
 * and the pointer 0.89).
 * Looks through the special-effect table for the first entry with this key (*key) and kind (and, for kinds 2 and 5,
 * whose first payload word is the parameter), takes a free instance slot (special_fx_free_slot), copies the entry into it
 * and returns that, or 0 when nothing matched (verified from the words). */
#include "special_fx.h"

OWN(0x410544, int special_fx_table_count);   /* entries in special_fx_table (verified: special_fx_table_load adds one per entry) */

SpecialFxEntry *special_fx_table_find(int *key, int kind, int parameter)
{
    int i = 0;
    SpecialFxEntry *found = 0;

    do {
        for (; i < special_fx_table_count; i++) {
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
    } while (0);
    return found;
}
