/* screen30_enter 0x1691d0: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Starts the clips of menu models 295 to 319 (slow = 1) and plays UI sound 197 (verified: disassembly; roles
 * inferred). */
#include "screen.h"

void screen30_enter(void)
{
    menu_models_start_clips(295, 319, 1);
    ui_sound_play(197);
}
