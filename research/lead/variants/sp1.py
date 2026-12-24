from ss1 import op3
from tryv import *
from al import asweep,put
from op import osweep
from ind import indent
import itertools
N='sound_positional_falloff'; t0=src(N); HEAD=t0[:t0.index('#include')]
LIB='''#define BUILT_AS_CXX
#include "sound.h"
#include "system.h"
#include "renderware.h"
#include "player.h"

/* Four floats kept together (the original copies them as two 8-byte halves). */
typedef struct { float x, y, z, w; } __attribute__((aligned(16))) Quad;

/* The listener's place and rows, a quad each. */
typedef struct {
    Quad eye;
    Quad row0;
    Quad row1;
    Quad row2;                   /* negated */
} ListenerQuads;
#define LISTENER ((ListenerQuads *)&sound_listener_position)

/* A voice's flag words read as single-bit fields (inferred: the original loads the 8-byte word they sit in). */
typedef struct {
    char unknown_00[0x84];
    unsigned int sound : 16;
    unsigned int group : 8;
    unsigned int unknown_24 : 1;
    unsigned int positional : 1;    /* bit 25: it has a place */
    unsigned int unknown_26 : 1;
    unsigned int streamed : 1;
    unsigned int curve : 2;         /* bits 28-29: how it falls off */
    unsigned int own_range : 1;     /* bit 30: range below is its own */
    unsigned int unknown_31 : 1;
    unsigned int panned : 1;        /* +0x88 bit 0 */
    unsigned int stereo : 1;
    unsigned int unknown_2 : 1;
    unsigned int surround : 1;      /* bit 3: a second pair of speakers */
    unsigned int unknown_4 : 4;
    unsigned int directional : 1;   /* bit 8 */
    unsigned int unknown_9 : 15;
    unsigned int range : 8;         /* bits 24-31 */
} __attribute__((aligned(8))) VoiceBits;
#define BITS(v) ((VoiceBits *)(v))

/* x between lowest and highest. */
#define HELD(x, lowest, highest) ((x) < (lowest) ? (lowest) : (highest) < (x) ? (highest) : (x))
/* A pan value: x as a short, 0 at least and the limit at most. */
#define PAN(x, limit) ((short)(x) < 0 ? 0 : (short)(limit) < (short)(x) ? (short)(limit) : (short)(x))

'''
F='''void sound_positional_falloff(SoundVoice *v)
{
    float full;
    float scaled;

    if (!v)
        return;
    full = sound_system.volume_limit * v->volume * v->ramp_value * v->occlusion_gain;
    if (BITS(v)->positional == 1) {
        Quad ear = { LISTENER->eye.x, LISTENER->eye.y, LISTENER->eye.z, 0.0f };
        Quad place = { v->position.x, v->position.y, v->position.z, 0.0f };
        Quad way = {};
        Quad distance = {};
        float range;
        float knee;

        __asm__ __volatile__(
            "lqc2 $vf1, 0(%0)\\n\\t"
            "lqc2 $vf2, 0(%1)\\n\\t"
            "vsub.xyzw $vf3, $vf1, $vf2\\n\\t"
            "vmul.xyzw $vf5, $vf3, $vf3\\n\\t"
            "vaddy.x $vf5, $vf5, $vf5\\n\\t"
            "vaddz.x $vf5, $vf5, $vf5\\n\\t"
            "vsqrt Q, $vf5x\\n\\t"
            "vwaitq\\n\\t"
            "vmulq.w $vf4, $vf0, Q\\n\\t"
            "vdiv Q, $vf0w, $vf4w\\n\\t"
            "vwaitq\\n\\t"
            "vmulq.xyzw $vf3, $vf3, Q\\n\\t"
            "sqc2 $vf3, 0(%2)\\n\\t"
            "sqc2 $vf4, 0(%3)"
            : : "r"(&place), "r"(&ear), "r"(&way), "r"(&distance) : "memory");
        v->doppler_prev = v->doppler_distance;
        v->doppler_distance = distance.w;
        if (BITS(v)->own_range)
            range = (float)BITS(v)->range;
        else
            range = (float)sound_system.default_range;
        if (BITS(v)->curve == 1)
            knee = range * 0.2f;
        else
            knee = range / 10.0f;
        if (BITS(v)->curve == 1) {
            if (range <= v->doppler_distance) {
                v->attenuation = 0.0f;
            } else if (v->doppler_distance < knee) {
                v->attenuation = 1.0f;
            } else {
                float slope = -1.0f / (range * 0.8f);

                v->attenuation = slope * v->doppler_distance + -slope * range;
                v->attenuation = HELD(v->attenuation, 0.0f, 1.0f);
            }
        } else if (BITS(v)->curve == 0) {
            if (range <= v->doppler_distance) {
                v->attenuation = 0.0f;
            } else if (v->doppler_distance < knee) {
                v->attenuation = 1.0f;
            } else {
                v->attenuation = 1.0f < 1.0f / powf(2.0f, v->doppler_distance / knee - 1.0f) ? 1.0f : 1.0f / powf(2.0f, v->doppler_distance / knee - 1.0f);
                v->attenuation = HELD(v->attenuation, 0.0f, 1.0f);
            }
        } else {
            if (range <= v->doppler_distance) {
                v->attenuation = 0.0f;
            } else {
                v->attenuation = 1.0f - 1.0f / powf(2.0f, (range - v->doppler_distance) / knee);
                v->attenuation = HELD(v->attenuation, 0.0f, 1.0f);
            }
        }
        scaled = full * v->attenuation;
        if (BITS(v)->directional && (sound_system.output_mode == 1 || sound_system.output_mode == 2)) {
            float left;
            float right;

            if (sound_system.output_mode == 1) {
                RwMatrix inverse;
                RwMatrix frame;
                RwV3d point __attribute__((aligned(16)));
                ListenerQuads ears;
                float angle;

                ears.eye = LISTENER->eye;
                ears.row0 = LISTENER->row2;
                ears.row1 = LISTENER->row1;
                ears.row2.x = -LISTENER->row0.x;
                ears.row2.y = -LISTENER->row0.y;
                ears.row2.z = -LISTENER->row0.z;
                ears.row2.w = -LISTENER->row0.w;
                point = *(RwV3d *)&v->position;
                frame.right = *(RwV3d *)&ears.row0;
                frame.up = *(RwV3d *)&ears.row1;
                frame.at = *(RwV3d *)&ears.row2;
                frame.pos = *(RwV3d *)&ears.eye;
                RwMatrixUpdate(&frame);
                RwMatrixInvert(&inverse, &frame);
                RwV3dTransformPoints(&point, &point, 1, &inverse);
                angle = atan2f(point.z, point.x);
                if (angle > 0.0f)
                    angle = 57.295776f * (6.2831855f - angle);
                else
                    angle = -angle * 57.295776f;
                if (v->surround_angle != -1.0f) {
                    if (v->surround_side) {
                        if (v->surround_angle >= 270.0f && angle <= 90.0f)
                            v->surround_side = 0;
                        else if (v->surround_angle <= 90.0f && angle >= 270.0f)
                            v->surround_side = 0;
                    } else {
                        if (v->surround_angle >= 270.0f && angle <= 90.0f)
                            v->surround_side = 2;
                        else if (v->surround_angle <= 90.0f && angle >= 270.0f)
                            v->surround_side = 1;
                    }
                }
                sound_surround_pan(v->surround_side, &left, &right, angle);
                v->surround_angle = angle;
            } else {
                Quad side = { LISTENER->row0.x, LISTENER->row0.y, LISTENER->row0.z, 0.5f };
                Quad ahead = { LISTENER->row2.x, LISTENER->row2.y, LISTENER->row2.z, 1.0f };

                __asm__ __volatile__(
                    "lqc2 $vf1, 0(%0)\\n\\t"
                    "lqc2 $vf2, 0(%1)\\n\\t"
                    "vmul.xyz $vf3, $vf1, $vf2\\n\\t"
                    "vaddy.x $vf3, $vf3, $vf3\\n\\t"
                    "vaddz.x $vf3, $vf3, $vf3\\n\\t"
                    "sqc2 $vf3, 0(%0)"
                    : : "r"(&side), "r"(&way) : "memory");
                right = sqrtf((side.x + 1.0f) * 0.5f);
                left = sqrtf((1.0f - side.x) * 0.5f);
            }
            v->pan_target[0] = (short)(scaled * left);
            v->pan_target[1] = (short)(scaled * right);
        } else {
            v->pan_target[0] = PAN(scaled * 0.70711f, full);
            v->pan_target[1] = PAN(scaled * 0.70711f, full);
        }
    } else {
        v->attenuation = 1.0f;
        if ((sound_system.output_mode == 1 || sound_system.output_mode == 2) && BITS(v)->panned) {
            float left = 0.5f - v->pan;
            float right;

            if (left < 0.0f)
                left = -left;
            right = v->pan + 0.5f;
            if (right < 0.0f)
                right = -right;
            if (BITS(v)->surround) {
                float spread = v->pan_spread;

                v->pan_target[2] = PAN(full * (spread + 0.5f), full);
                v->pan_target[3] = PAN(full * (spread + 0.5f), full);
                if (spread > 0.0f) {
                    float apart = left - right;
                    float share;

                    if ((double)apart < 0.0)
                        apart = -apart;
                    share = (1.0f - (spread + spread) * (spread + spread)) * apart;
                    right *= share;
                    left *= share;
                }
            }
            v->pan_target[0] = PAN(full * left, full);
            v->pan_target[1] = PAN(full * right, full);
        } else {
            v->pan_target[1] = PAN(full * 0.70711f, sound_system.volume_limit);
            v->pan_target[0] = v->param_12 = v->param_10 = v->pan_target[1];
        }
    }
}
'''
if __name__=='__main__': put(N,HEAD+LIB+F,'a')
