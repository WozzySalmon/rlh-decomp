/* matanim_level_load_hook_noop 0x14ff38: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Empty hook level_load calls with the new game state (verified: the words are `jr ra`). */
#include "level.h"

void matanim_level_load_hook_noop(int state)
{
}
