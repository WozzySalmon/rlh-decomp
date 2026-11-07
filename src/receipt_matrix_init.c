/* receipt_matrix_init 0x178ea0: sets six floats of the receipt model's matrix block (0x41e1e0) (verified offsets; roles open). */
#include "screen.h"

void receipt_matrix_init(void)
{
    receipt_matrix[0x38 / 4] = 1.5f;
    receipt_matrix[0x48 / 4] = -0.44f;
    receipt_matrix[0x40 / 4] = 0.11f;
    receipt_matrix[0x44 / 4] = -0.025f;
    receipt_matrix[0x10 / 4] = 1.5f;
    receipt_matrix[0x24 / 4] = 1.5f;
}
