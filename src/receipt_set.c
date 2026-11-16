/* receipt_set 0x179120: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Sets up the receipt model's matrix and stores the receipt's two arguments (verified). */
#include "receipt.h"

void receipt_set(void *items, int count)
{
    receipt_matrix_init();
    receipt_state.items = items;
    receipt_state.count = count;
}
