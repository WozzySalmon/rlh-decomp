/* cct_menu_flags 0x168b40: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Marks which CCT menu rows can be picked: Exit always, the others unless their trigger, actor or flag is the
 * unset value. */
#include "cct.h"

void cct_menu_flags(void)
{
    cct_row_valid[3] = 1;
    cct_row_valid[0] = cct_screen.ventilation_flag != 0xff;
    cct_row_valid[1] = cct_screen.actor_decl != -1;
    cct_row_valid[2] = cct_screen.security_flag != 0xff;
}
