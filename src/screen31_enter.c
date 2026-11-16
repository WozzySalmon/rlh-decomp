/* screen31_enter 0x169280: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Clears the trigger numbered by the CCT screen's flag_use word (cct_screen +0x64; verified: disassembly). */
#include "screen.h"
#include "cct.h"
#include "trigger.h"

void screen31_enter(void)
{
    trigger_set(cct_screen.flag_use, 0);
}
