/* receipt_set 0x179120: sets up the receipt model's matrix and stores the receipt's two arguments (verified). */
#include "receipt.h"

void receipt_set(void *items, int count)
{
    receipt_matrix_init();
    receipt_state.items = items;
    receipt_state.count = count;
}
