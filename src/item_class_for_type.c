/* item_class_for_type 0x1b3ed8: the actor kind of an item type, by range
 * (verified from the compares; 0x11f-0x132 weapons give 0xc). */
#include "inventory.h"

int item_class_for_type(int type)
{
    if ((unsigned int)(type - 136) < 76) return 0x1c;
    if ((unsigned int)(type - 214) < 5) return 0x17;
    if ((unsigned int)(type - 221) < 31) return 0x1d;
    if ((unsigned int)(type - 254) < 5) return 0x1e;
    if ((unsigned int)(type - 261) < 3) return 0x1f;
    if ((unsigned int)(type - 266) < 19) return 0x20;
    if ((unsigned int)(type - 287) < 20) return 0xc;
    if ((unsigned int)(type - 309) < 19) return 0x32;
    if ((unsigned int)(type - 110) > 23) return 0;
    return 0x13;
}
