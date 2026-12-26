/* decal_clear 0x1deb80: Clears the decal pool (verified). */
#include "decal.h"
#include "system.h"

void decal_clear(void)
{
    memset(decal_slots, 0, sizeof(decal_slots));
}
