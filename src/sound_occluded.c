/* sound_occluded 0x15e008: asks the registered occlusion tester whether the voice's position is hidden from the listener; 0 for a null voice or when occlusion is not enabled (system flag bit 8). */
#include "sound.h"

int sound_occluded(SoundVoice *v)
{
    float gain;

    if (v == 0)
        return 0;
    if (!((sound_system.flags >> 8) & 1))
        return 0;
    gain = 0.0f;
    return sound_occlusion_test(&sound_listener_position, &v->position, &gain);
}
