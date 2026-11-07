/* screen14_enter 0x179170: sets the receipt's active flag (verified). */
#include "receipt.h"

void screen14_enter(void)
{
    receipt_state.active = 1;
}
