/* receipt_matrix_init 0x178ea0: sets six floats of the receipt model's matrix block (receipt_state.model, 0x41e1f0) (verified offsets; roles open). */
#include "receipt.h"

void receipt_matrix_init(void)
{
    receipt_state.model[(0x38 - 0x10) / 4] = 1.5f;
    receipt_state.model[(0x48 - 0x10) / 4] = -0.44f;
    receipt_state.model[(0x40 - 0x10) / 4] = 0.11f;
    receipt_state.model[(0x44 - 0x10) / 4] = -0.025f;
    receipt_state.model[(0x10 - 0x10) / 4] = 1.5f;
    receipt_state.model[(0x24 - 0x10) / 4] = 1.5f;
}
