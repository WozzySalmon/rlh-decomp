/* sound_volume_table_init 0x15e860: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Fills the first 461 floats of sound_gain_table with 10^(x / 20) for x = -46.0 up in steps of 0.1 (the step
 * added to a float each time, not multiplied; verified: disassembly and the port's note). */
#include "sound.h"
#include "system.h"

void sound_volume_table_init(void)
{
    float *entry = &sound_gain_table[0][0];
    float db = -46.0f;
    int i;

    for (i = 460; i >= 0; i--) {
        *entry = powf(10.0f, db / 20.0f);
        db += 0.1f;
        entry++;
    }
}
