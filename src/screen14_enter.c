/* screen14_enter 0x179170: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Sets the receipt's active flag (verified). */
#include "receipt.h"

void screen14_enter(void)
{
    receipt_state.active = 1;
}
