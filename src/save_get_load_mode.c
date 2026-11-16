/* save_get_load_mode 0x1cc760: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * returns the save/load mode word (verified). */
#include "save.h"

int save_get_load_mode(void)
{
    return save_load_mode;
}
