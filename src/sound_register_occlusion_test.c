/* sound_register_occlusion_test 0x15f560: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Registers the occlusion tester (verified: disassembly): -4 if sound is off; -2 if `test` is null; -5 if one
 * is registered already (flags bit 8). Else stores the tester in this file's word, the test interval
 * (voice updates between tests; 0 becomes 1) and the fade length (a whole word at +0x34, though the header's
 * field is the halfword the fade reads) in the sound system, sets flags bit 8 and returns 0. */
#include "sound.h"

OWN(0x40fb04, int (*sound_occlusion_test)(RwV3d *listener, RwV3d *source, float *gain));

int sound_register_occlusion_test(int (*test)(RwV3d *listener, RwV3d *source, float *gain), unsigned int interval, int fade)
{
    if (!(sound_system.flags & 1))
        return -4;
    if (test == 0)
        return -2;
    if (interval == 0)
        interval = 1;
    if ((sound_system.flags >> 8) & 1)
        return -5;
    sound_system.occlusion_interval = interval;
    sound_system.flags |= 0x100;
    *(int *)&sound_system.occlusion_fade = fade;
    sound_occlusion_test = test;
    return 0;
}
