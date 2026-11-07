/* shield_flash_timers_update 0x1b9ad8: adds 1/30 s to every flash timer of the shield effects in use. */
#include "shield.h"

void shield_flash_timers_update(void)
{
    int i;
    unsigned int j;

    for (i = 0; i < 4; i++) {
        if (shield_effects[i].active && shield_effects[i].flash_count) {
            j = 0;
            do {
                shield_effects[i].flashes[j].timer += 1.0f / 30.0f;
                j++;
            } while (j < shield_effects[i].flash_count);
        }
    }
}
