/* effect_sine_table_init 0x17cae8: Fills the 2048-entry sine table with sinf(i * 2 pi / 2048) (verified from the
 * words). */
#include "effect.h"
#include "system.h"

void effect_sine_table_init(void)
{
    int i;

    for (i = 0; i < 2048; i++)
        particle_sin_table[i] = sinf((float)i * 6.283184f * (1.0f / 2048.0f));
}
