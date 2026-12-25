/* special_fx_table_find 0x1c2ab0: byte for byte the original's (match_check.py: MATCH, 2026-12-24, since the two
 * cases, with and without a parameter, each take the slot and copy the entry: GCC merges the two into one after it
 * has chosen the registers).
 * Looks through the special-effect table for the first entry with this key (*key) and kind (and, for kinds 2 and 5,
 * whose first payload word is the parameter), takes a free instance slot (special_fx_free_slot), copies the entry
 * into it and returns that, or 0 when nothing matched (verified from the words). */
#include "special_fx.h"

OWN(0x410544, int special_fx_table_count);   /* entries in special_fx_table (verified: special_fx_table_load adds one per entry) */

SpecialFxEntry *special_fx_table_find(int *key, int kind, int parameter)
{
    int i;
    SpecialFxEntry *found = 0;

    for (i = 0; i < special_fx_table_count; i++) {
        SpecialFxEntry *entry = &special_fx_table[i];

        if (entry->key == *key && special_fx_table[i].kind == kind) {
            if (kind == 2 || kind == 5) {
                if (parameter == special_fx_table[i].payload.word[0]) {
                    found = special_fx_free_slot();
                    *found = *entry;
                    break;
                }
            } else {
                found = special_fx_free_slot();
                *found = *entry;
                break;
            }
        }
    }
    return found;
}
