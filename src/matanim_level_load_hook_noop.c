/* matanim_level_load_hook_noop 0x14ff38: Empty hook level_load calls with the new game state (verified: the words are
 * `jr ra`). */
#include "level.h"

void matanim_level_load_hook_noop(int state)
{
}
