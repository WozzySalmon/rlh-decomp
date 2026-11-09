/* special_fx_table_find 0x1c2ab0: UNCHECKED (match_check.py: NO MATCH, 22 words differ, ours 59 words, original 59; registers only: the original has found in t0, the table base in t1 and the index in t2; ours has them in t2, t0 and t1).
 * Looks through the special-effect table for the first entry with this key (*key) and kind (and, for kinds 2 and 5, whose first payload word is the parameter), takes a free instance slot (special_fx_free_slot), copies the entry into its data and returns that, or 0 when nothing matched (verified from the words). */
#include "special_fx.h"

OWN(0x410544, int special_fx_table_count);   /* entries in special_fx_table (verified: special_fx_table_load adds one per entry) */

SpecialFxEntry *special_fx_table_find(int *key, int kind, int parameter)
{
    SpecialFxEntry *found;
    int i;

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
