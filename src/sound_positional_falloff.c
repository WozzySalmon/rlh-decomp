/* sound_positional_falloff 0x15ce90: works out a voice's loudness for the left and right sides (pan_target[0..3], or the current pan too for a flat sound) from its volume, its distance from the listener (falloff curve by bits_84 bits 28-29, range by bit 30) and, with output_mode 1 or 2, the direction it comes from. */
#include "sound.h"
#include "system.h"

float powf(float x, float y);                       /* libm 0x282c00 */
float atan2f(float y, float x);                     /* libm 0x282820 */
void *RwMatrixUpdate(RwMatrix *matrix);             /* 0x23d1a8 */
void *RwMatrixInvert(RwMatrix *out, RwMatrix *in);  /* 0x23c788 */
void *RwV3dTransformPoints(RwV3d *out, RwV3d *in, int count, void *matrix);   /* 0x23f470 */

/* What is stored in a pan halfword: x as an int, 0 when its short is negative, the limit when that is smaller (as a short). */
static short pan_clamp(float x, float limit)
{
    int t = (int)x;
    short s = (short)t;
    int l;

    if (s < 0)
        return 0;
    l = (int)limit;
    if ((short)l < s)
        t = l;
    return (short)t;
}

void sound_positional_falloff(SoundVoice *v)
{
    float full, att, scaled;
    float dir[4] __attribute__((aligned(16)));
    float len4[4] __attribute__((aligned(16)));
    float vpos[4] __attribute__((aligned(16)));
    float lpos[4] __attribute__((aligned(16)));
    float left, right;

    if (v == 0)
        return;
    full = sound_system.volume_limit * v->volume * v->ramp_value * v->occlusion_gain;

    if (!((v->bits_84 >> 25) & 1)) {
        /* a sound without a position */
        v->attenuation = 1.0f;
        if ((unsigned int)(sound_system.output_mode - 1) < 2 && (v->bits_88 & 1)) {
            float f21 = 0.5f - v->pan;
            float f22 = v->pan + 0.5f;
            float spread = 0.0f;

            if (f21 < 0.0f)
                f21 = -f21;
            if (f22 < 0.0f)
                f22 = -f22;
            if ((v->bits_88 >> 3) & 1) {
                float w;

                spread = v->pan_spread;
                w = full * (spread + 0.5f);
                v->pan_target[2] = pan_clamp(w, full);
                v->pan_target[3] = pan_clamp(w, full);
                if (0.0f < spread) {
                    float d = f21 - f22;
                    float k;

                    if (dpcmp(fptodp(d), 0) < 0)
                        d = -d;
                    k = (1.0f - (spread + spread) * (spread + spread)) * d;
                    f22 = f22 * k;
                    f21 = f21 * k;
                }
            }
            v->pan_target[0] = pan_clamp(full * f21, full);
            v->pan_target[1] = pan_clamp(full * f22, full);
        } else {
            short s = pan_clamp(full * 0.70711f, sound_system.volume_limit);

            v->pan_target[1] = s;
            v->param_10 = s;
            v->param_12 = s;
            v->pan_target[0] = s;
        }
        return;
    }

    /* a sound at a place: its direction and distance from the listener, on VU0 */
    vpos[0] = v->position.x; vpos[1] = v->position.y; vpos[2] = v->position.z; vpos[3] = 0.0f;
    lpos[0] = sound_listener_position.x; lpos[1] = sound_listener_position.y; lpos[2] = sound_listener_position.z; lpos[3] = 0.0f;
    __asm__ __volatile__(
        "lqc2 $vf1, %2\n\t"
        "lqc2 $vf2, %3\n\t"
        "vsub.xyzw $vf3, $vf1, $vf2\n\t"
        "vmul.xyzw $vf5, $vf3, $vf3\n\t"
        "vaddy.x $vf5, $vf5, $vf5\n\t"
        "vaddz.x $vf5, $vf5, $vf5\n\t"
        "vsqrt Q, $vf5x\n\t"
        "vwaitq\n\t"
        "vmulq.w $vf4, $vf0, Q\n\t"
        "vdiv Q, $vf0w, $vf4w\n\t"
        "vwaitq\n\t"
        "vmulq.xyzw $vf3, $vf3, Q\n\t"
        "sqc2 $vf3, %0\n\t"
        "sqc2 $vf4, %1"
        : "=m"(dir), "=m"(len4), "+m"(vpos), "+m"(lpos));
    v->doppler_prev = v->doppler_distance;
    v->doppler_distance = len4[3];

    {
        float range, knee, dist = v->doppler_distance;
        int kind = (v->bits_84 >> 28) & 3;

        if ((v->bits_84 >> 30) & 1)
            range = (float)(unsigned char)(v->bits_88 >> 24);
        else
            range = (float)sound_system.default_range;
        if (kind == 1)
            knee = range * 0.2f;
        else
            knee = range / 10.0f;

        if (kind == 1) {
            if (range <= dist) {
                att = 0.0f;
            } else if (dist < knee) {
                att = 1.0f;
            } else {
                float a = -1.0f / (range * 0.8f);

                att = a * dist + (-a) * range;
                if (att < 0.0f)
                    att = 0.0f;
                else if (1.0f < att)
                    att = 1.0f;
            }
        } else if (kind == 0) {
            if (range <= dist) {
                att = 0.0f;
            } else if (dist < knee) {
                att = 1.0f;
            } else {
                if (1.0f < 1.0f / powf(2.0f, dist / knee - 1.0f))
                    att = 1.0f;
                else
                    att = 1.0f / powf(2.0f, dist / knee - 1.0f);
                if (att < 0.0f)
                    att = 0.0f;
                else if (1.0f < att)
                    att = 1.0f;
            }
        } else {
            if (range <= dist) {
                att = 0.0f;
            } else {
                att = 1.0f - 1.0f / powf(2.0f, (range - dist) / knee);
                if (att < 0.0f)
                    att = 0.0f;
                else if (1.0f < att)
                    att = 1.0f;
            }
        }
        v->attenuation = att;
    }
    scaled = full * v->attenuation;

    if (!((v->bits_88 >> 8) & 1) || (unsigned int)(sound_system.output_mode - 1) >= 2) {
        v->pan_target[0] = pan_clamp(scaled * 0.70711f, full);
        v->pan_target[1] = pan_clamp(scaled * 0.70711f, full);
        return;
    }

    if (sound_system.output_mode == 1) {
        /* the angle of the sound round the listener, in degrees, in the listener's own frame */
        RwMatrix m, inv;
        RwV3d pt;
        float a, deg, last, pair[2];
        SoundListener *L = &sound_listener;

        m.right.x = L->row2_negated.x; m.right.y = L->row2_negated.y; m.right.z = L->row2_negated.z; m.flags = 0;
        m.up.x = L->row1.x; m.up.y = L->row1.y; m.up.z = L->row1.z; m.pad1 = 0;
        m.at.x = -L->row0.x; m.at.y = -L->row0.y; m.at.z = -L->row0.z; m.pad2 = 0;
        m.pos.x = L->eye.x; m.pos.y = L->eye.y; m.pos.z = L->eye.z; m.pad3 = 0;
        pt.x = v->position.x; pt.y = v->position.y; pt.z = v->position.z;
        RwMatrixUpdate(&m);
        RwMatrixInvert(&inv, &m);
        RwV3dTransformPoints(&pt, &pt, 1, &inv);
        a = atan2f(pt.z, pt.x);
        if (0.0f < a)
            deg = 57.295776f * (6.2831855f - a);
        else
            deg = -a * 57.295776f;

        last = v->surround_angle;
        if (last != -1.0f) {
            if (v->surround_side == 0) {
                if (270.0f <= last) {
                    if (deg <= 90.0f)
                        v->surround_side = 2;
                } else if (last <= 90.0f) {
                    if (270.0f <= deg)
                        v->surround_side = 1;
                }
            } else {
                if (270.0f <= last && deg <= 90.0f)
                    v->surround_side = 0;
                else if (last <= 90.0f && 270.0f <= deg)
                    v->surround_side = 0;
            }
        }
        sound_surround_pan(v->surround_side, &pair[0], &pair[1], deg);
        v->surround_angle = deg;
        left = pair[0];
        right = pair[1];
    } else {
        float d = sound_listener.row0.x * dir[0] + sound_listener.row0.y * dir[1] + sound_listener.row0.z * dir[2];

        right = fpu_sqrt((d + 1.0f) * 0.5f);
        left = fpu_sqrt((1.0f - d) * 0.5f);
    }
    v->pan_target[0] = (short)(int)(scaled * left);
    v->pan_target[1] = (short)(int)(scaled * right);
}
