/* level_set_load_flag_second_arg 0x1ea1e0: byte for byte the original's (match_check.py: MATCH, 2026-11-13,
 * written).
 * Ignores its first argument and calls level_set_load_flag with its second (verified: the
 * words are a jump with a1 moved to a0). */
#include "level_data.h"

void level_set_load_flag_second_arg(int unused, int value)
{
    level_set_load_flag(value);
}
