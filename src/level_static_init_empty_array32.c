/* level_static_init_empty_array32 0x1ea0a8: byte for byte the original's (match_check.py: MATCH, 2026-11-13,
 * written).
 * Static constructor for an array of 32 objects whose constructor was emptied:
 * only the counting loop is left (counter 31 down to -1; the run from the global constructor table at 0x3f4ac4 is the
 * export's note, inferred). */
#include "level_data.h"

void level_static_init_empty_array32(void)
{
    int i;

    i = 31;
    do {
    } while (--i != -1);
}

/* level_data_read_done 0x1ea0d8 (no export entry: in level_static_init_empty_array32's range): the empty
 * completion callback level_data_read_to_buffer passes (verified: jr ra). */
void level_data_read_done(int arg1, int arg2)
{
}
