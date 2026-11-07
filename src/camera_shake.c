/* camera_shake 0x19fc68: starts a camera shake (when the camera has shaking on): stores its amplitude, period, decay and duration with a 1/30 s step, and rumbles the pad with a strength from the amplitude (capped at 255). */
#include "camera.h"

void rumble_large(int pad, int strength, float seconds, float f13);   /* 0x1ac990 */

void camera_shake(Camera *camera, float amplitude, float period, float decay, float duration)
{
    int strength;

    if (!camera->shake_enabled)
        return;
    camera->shake_duration = duration;
    camera->shake_step = 1.0f / 30.0f;
    camera->shake_amplitude = amplitude;
    camera->shake_period = period;
    camera->shake_decay = decay;
    strength = (int)(__builtin_fabsf(amplitude) * 5000.0f);
    if (strength >= 256)
        strength = 255;
    rumble_large(0, strength, period, decay);
}
