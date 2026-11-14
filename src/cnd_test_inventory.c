/* cnd_test_inventory 0x1c8410: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since it is written straight-line as the original is: memset the terms, the six terms unrolled, and the copy through the by-value argument (cnd_test_item_in_hand's shape)).
 * The inventory condition. Six terms, each
 * "the item in word +0x08, +0x10, ... is held" (inventory_find nonzero),
 * the word after each the operator to the next; combined by cnd_combine;
 * returns the word at +0x34 if true, else +0x38 (verified). `args` is the
 * action record + 4. */
#include "script.h"
#include "inventory.h"
#include "system.h"

int cnd_test_inventory(int *args)
{
    CndTermsRaw arg;
    CndTermsRaw t;

    memset(&t, 0, sizeof(t));
    t.w[0] = inventory_find(args[2]) != 0;
    t.w[1] = args[3];
    t.w[2] = inventory_find(args[4]) != 0;
    t.w[3] = args[5];
    t.w[4] = inventory_find(args[6]) != 0;
    t.w[5] = args[7];
    t.w[6] = inventory_find(args[8]) != 0;
    t.w[7] = args[9];
    t.w[8] = inventory_find(args[10]) != 0;
    t.w[9] = args[11];
    t.w[10] = inventory_find(args[12]) != 0;
    arg = t;
    return cnd_combine(arg) ? args[0xd] : args[0xe];
}
