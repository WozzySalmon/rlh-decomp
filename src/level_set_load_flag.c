/* level_set_load_flag 0x1ea1d8: byte for byte the original's (match_check.py: MATCH, 2026-11-13, written).
 * Stores its argument in the level data file's read position (the word at 0x410a18; verified: the
 * words are one gp-relative store; the name is the export's). The original's file owns that word gp-relative. */
#include "level_data.h"

OWN(0x410a18, int level_data_offset);

void level_set_load_flag(int value)
{
    level_data_offset = value;
}
