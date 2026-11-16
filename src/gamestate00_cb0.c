/* gamestate00_cb0 0x169b48: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Game state 0's enter: pushes screen 33, then pushes and enters screen 32 (verified: disassembly; roles
 * inferred). */
#include "screen.h"

void gamestate00_cb0(void)
{
    screen_push(33);
    screen_push_enter(32, 0);
}
