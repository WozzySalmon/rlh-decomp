/* sound_pitch_table_init 0x15e918: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Fills the 720 halfwords of sound_pitch_table with 2^(12 + (i - 360) / 120) truncated, in double arithmetic:
 * 4096 at index 360, a factor of 2 every 120 entries (verified: disassembly and the port's note). */
#include "sound.h"
#include "system.h"

void sound_pitch_table_init(void)
{
    unsigned short *entry = sound_pitch_table;
    int i = 0;

    do {
        *entry = (unsigned int)pow(2.0, dpadd(12.0, (double)(i - 360) / 120.0));
        i++;
        entry++;
    } while (i < 720);
}
