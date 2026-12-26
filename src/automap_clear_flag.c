/* automap_clear_flag 0x165648: Clears the automap's opened flag.
 * Written this way to match: the flag is the floor table's. */
#include "automap.h"

void automap_clear_flag(void)
{
    automap_floor_table.opened = 0;
}
