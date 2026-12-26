/* receipt_matrix_init 0x178ea0: Sets six floats of the receipt model's matrix block (receipt_state.model, 0x41e1f0)
 * (verified offsets; roles open).
 * Written this way to match: the four constants are named locals and the stores go 0x48, 0x40, 0x44, 0x10, 0x24, 0x38
 * (the scheduler then emits 0x38 first). */
#include "receipt.h"

void receipt_matrix_init(void)
{
    float one_and_half = 1.5f, c11 = 0.11f, c025 = -0.025f, c44 = -0.44f;

    receipt_state.model[(0x48 - 0x10) / 4] = c44;
    receipt_state.model[(0x40 - 0x10) / 4] = c11;
    receipt_state.model[(0x44 - 0x10) / 4] = c025;
    receipt_state.model[(0x10 - 0x10) / 4] = one_and_half;
    receipt_state.model[(0x24 - 0x10) / 4] = one_and_half;
    receipt_state.model[(0x38 - 0x10) / 4] = one_and_half;
}
