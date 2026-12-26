/* shield_effects_clear 0x1b9ac0: Clears the 4 shield effect records (memset 1456 bytes at 0x3647b0; verified). */
#include "shield.h"
#include "system.h"

void shield_effects_clear(void)
{
    memset(shield_effects, 0, sizeof(shield_effects));
}
