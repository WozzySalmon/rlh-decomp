/* save_get_load_mode 0x1cc760: Returns the save/load mode word (verified). */
#include "save.h"

int save_get_load_mode(void)
{
    return save_load_mode;
}
