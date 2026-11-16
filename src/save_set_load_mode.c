/* save_set_load_mode 0x1cc758: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Stores the load mode (1 = a fresh start on arrival). */
#include "save.h"

void save_set_load_mode(int mode)
{
    save_load_mode = mode;
}
