/* sound_occluded 0x15e008: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the two early
 * returns are one guarded body with `return 0` after it, and sound_occlusion_test is this file's own gp-relative
 * data, declared OWN).
 * Asks the registered occlusion tester whether the voice's position is hidden from the listener; 0 for a null
 * voice or when occlusion is not enabled (system flag bit 8). */
#include "sound.h"

/* The original file's own small data: the tester sound_register_occlusion_test stores, which the original reaches
 * gp-relative (sound.h names it at this address; the match build defines it here so the assembler knows it). */
OWN(0x40fb04, int (*sound_occlusion_test)(RwV3d *listener, RwV3d *source, float *gain));

int sound_occluded(SoundVoice *v)
{
    float gain;

    if (v != 0 && ((sound_system.flags >> 8) & 1)) {
        gain = 0.0f;
        return sound_occlusion_test(&sound_listener_position, &v->position, &gain);
    }
    return 0;
}
