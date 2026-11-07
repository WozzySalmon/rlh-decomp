/* sound_out_of_range 0x15da18: the voice's distance from the listener against its audible range, giving an attenuation 0..1 by the voice's falloff kind (bits_84 bits 28-29: 1 a straight line from 0.2 of the range, 0 and 2/3 a power-of-two curve, the latter two measured from the far end); returns 1 when that is 0 (too far to hear), or for a null voice. */
#include "sound.h"
#include "system.h"

float powf(float x, float y);                       /* libm 0x282c00 */

int sound_out_of_range(SoundVoice *v)
{
    float dist, range, knee, g;
    int kind;

    if (v == 0)
        return 1;
    dist = vu0_distance(&sound_listener_position, &v->position);
    if ((v->bits_84 >> 30) & 1)
        range = (float)(unsigned char)(v->bits_88 >> 24);
    else
        range = (float)sound_system.default_range;
    kind = (v->bits_84 >> 28) & 3;
    if (kind == 1)
        knee = range * 0.2f;
    else
        knee = range / 10.0f;

    if (kind == 1) {
        if (range <= dist) {
            g = 0.0f;
        } else if (dist < knee) {
            g = 1.0f;
        } else {
            float a = -1.0f / (range * 0.8f);

            g = a * dist + (-a) * range;
            if (g < 0.0f)
                g = 0.0f;
            else if (1.0f < g)
                g = 1.0f;
        }
    } else if (kind == 0) {
        if (dist < knee) {
            g = 1.0f;
        } else if (range < dist) {
            g = 0.0f;
        } else {
            if (1.0f < 1.0f / powf(2.0f, dist / knee - 1.0f))
                g = 1.0f;
            else
                g = 1.0f / powf(2.0f, dist / knee - 1.0f);
            if (g < 0.0f)
                g = 0.0f;
            else if (1.0f < g)
                g = 1.0f;
        }
    } else {
        if (range < dist) {
            g = 0.0f;
        } else {
            g = 1.0f - 1.0f / powf(2.0f, (range - dist) / knee);
            if (g < 0.0f)
                g = 0.0f;
            else if (1.0f < g)
                g = 1.0f;
        }
    }
    return !(0.0f < g);
}
