/* camera_shake 0x19fc68: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the stores are
 * written in the original's order (amplitude, period, decay, duration, step) before the strength computation,
 * which gives the original's register choice and schedule).
 * Starts a camera shake (when the camera has shaking on): stores its amplitude, period, decay and duration with a
 * 1/30 s step, and rumbles the pad with a strength from the amplitude (capped at 255). */
#include "camera.h"
#include "weapon.h"


void camera_shake(Camera *camera, float amplitude, float period, float decay, float duration)
{
    int strength;

    if (!camera->shake_enabled)
        return;
    camera->shake_amplitude = amplitude;
    camera->shake_period = period;
    camera->shake_decay = decay;
    camera->shake_duration = duration;
    camera->shake_step = 1.0f / 30.0f;
    strength = (int)(__builtin_fabsf(amplitude) * 5000.0f);
    if (strength >= 256)
        strength = 255;
    rumble_large(0, strength, period, decay);
}
