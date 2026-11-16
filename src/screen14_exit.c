/* screen14_exit 0x179160: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Clears the receipt's active flag (verified). */
#include "receipt.h"

void screen14_exit(void)
{
    receipt_state.active = 0;
}
