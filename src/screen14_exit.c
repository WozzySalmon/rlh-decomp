/* screen14_exit 0x179160: Clears the receipt's active flag (verified). */
#include "receipt.h"

void screen14_exit(void)
{
    receipt_state.active = 0;
}
