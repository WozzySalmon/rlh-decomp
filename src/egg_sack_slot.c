/* egg_sack_slot 0x12e808: The index of the sack in the table of 32 registered sacks, 32 when it is not there. */
#include "egg.h"

int egg_sack_slot(Actor *sack)
{
    int i;

    for (i = 0; i < 32; i++)
        if (egg_sack_table[i].sack == sack)
            break;
    return i;
}
