/* cnd_test_inventory 0x1c8410: the inventory condition. Six terms, each
 * "the item in word +0x08, +0x10, ... is held" (inventory_find nonzero),
 * the word after each the operator to the next; combined by cnd_combine;
 * returns the word at +0x34 if true, else +0x38 (verified). `args` is the
 * action record + 4. */
#include "script.h"
#include "inventory.h"

int cnd_test_inventory(int *args)
{
    CndTermsRaw t;
    int i;

    for (i = 0; i < 6; i++) {
        t.w[i * 2] = inventory_find(args[2 + i * 2]) != 0;
        if (i < 5)
            t.w[i * 2 + 1] = args[3 + i * 2];
    }
    return cnd_combine(t) ? args[0xd] : args[0xe];
}
