/* sound_occlusion_update 0x15de38: every occlusion_interval updates asks the tester whether the voice is hidden,
 * and starts a fade of its occlusion gain (flag 0x8000) to the tester's gain, or back to 1.0 when it clears; a
 * state-4 voice fades, any other jumps; steps the fade one tick; counts the update. */
#include "sound.h"

void sound_occlusion_update(SoundVoice *v)
{
    unsigned int count;
    float target;
    unsigned int bits;

    if (v == 0)
        return;
    count = v->update_count;
    if ((sound_system.flags >> 8) & 1) {
        float gain = 0.0f;

        if (count % sound_system.occlusion_interval == 0) {
            if (sound_occlusion_test(&sound_listener_position, &v->position, &gain)) {
                if (v->state != 4) {
                    v->bits_88 |= 0x200;
                    v->occlusion_gain = gain;
                    goto fade_step;
                }
                if ((v->bits_88 >> 9) & 1)
                    goto fade_step;
                bits = v->bits_88 | 0x200;
                target = gain;
            } else {
                if (((v->bits_88 >> 9) & 1) != 1)
                    goto fade_step;
                bits = v->bits_88 & ~0x200;
                target = 1.0f;
            }
            v->flags |= 0x8000;
            v->bits_88 = bits;
            v->occlusion_from = v->occlusion_gain;
            v->occlusion_total = sound_system.occlusion_fade;
            v->occlusion_to = target;
            v->occlusion_left = sound_system.occlusion_fade;
        }
    }
fade_step:
    count = v->update_count;
    if (v->flags & 0x8000) {
        float t;
        unsigned short left = v->occlusion_left;

        if (v->occlusion_left <= 0) {
            v->flags &= 0x7fff;
            t = 0.0f;
        } else {
            t = (float)v->occlusion_left / (float)(short)v->occlusion_total;
        }
        v->occlusion_gain = v->occlusion_from * t + v->occlusion_to * (1.0f - t);
        v->occlusion_left = left - sound_system.tick;
    }
    v->update_count = count + 1;
}
