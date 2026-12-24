/* sound_positional_falloff, a closer start than src/ (2026-12-24, built as C++: 286 words off, the same count of
 * instructions; src/ is 656 off). A quad (four floats) is built in one of its own and copied as two 8-byte halves; the
 * voice's flag bits are taken from the 8-byte words they sit in. Left: in the original the voice's position is read only
 * after the listener's quad is stored, as if the two might overlap. Not replay-checked. */
#define BUILT_AS_CXX
#include "sound.h"
#include "system.h"
#include "renderware.h"
#include "player.h"

/* Four floats kept together (the original copies them as two 8-byte halves). */
typedef struct { float x, y, z, w; } __attribute__((aligned(16))) Quad;

/* Builds a quad in one of its own and copies it. */
#define SET_QUAD(o, a, b, c, d) \
    { \
        Quad q; \
        float w = (d); \
        q.x = (a); \
        q.y = (b); \
        q.z = (c); \
        q.w = w; \
        (o) = q; \
    }

/* The first three of a quad, copied as the 8 and 4 bytes they are (a 16-byte aligned point). */
typedef RwV3d AlignedPoint __attribute__((aligned(16)));
#define COPY_POINT(o, q) (*(AlignedPoint *)&(o) = *(AlignedPoint *)&(q))

/* The listener's place and rows, a quad each. */
typedef struct {
    Quad eye;
    Quad row0;
    Quad row1;
    Quad row2;                   /* negated */
} ListenerQuads;
#define LISTENER ((ListenerQuads *)&sound_listener_position)

/* One bit of the voice's flag words, which the original loads as the 8-byte words they sit in: bits_84's (the high half of
 * the word at +0x80) and bits_88's. */
#define BIT_84(v, n) ((int)(*(unsigned long long *)&(v)->bits_80 >> (32 + (n))) & 1)
#define BIT_88(v, n) ((int)(*(unsigned long long *)&(v)->bits_88 >> (n)) & 1)
#define CURVE(v) ((int)(*(unsigned long long *)&(v)->bits_80 >> 60) & 3)   /* bits 28-29: how it falls off */

static __inline__ int has_place(SoundVoice *v)
{
    return BIT_84(v, 25);
}

/* x between lowest and highest. */
#define HELD(x, lowest, highest) ((x) < (lowest) ? (lowest) : (highest) < (x) ? (highest) : (x))
/* A pan value: x as a short, 0 at least and the limit at most. */
#define PAN(x, limit) ((short)(x) < 0 ? 0 : (short)(limit) < (short)(x) ? (short)(limit) : (short)(x))

void sound_positional_falloff(SoundVoice *v)
{
    float full;
    float scaled;

    if (!v)
        return;
    full = sound_system.volume_limit * v->volume * v->ramp_value * v->occlusion_gain;
    if (has_place(v) == 1) {
        Quad ear;
        SET_QUAD(ear, LISTENER->eye.x, LISTENER->eye.y, LISTENER->eye.z, 0.0f);
        Quad place;
        {
            RwV3d *from = &v->position;

            SET_QUAD(place, from->x, from->y, from->z, 0.0f);
        }
        Quad way = {};
        Quad distance = {};
        float range;
        float knee;

        __asm__ __volatile__(
        "lqc2 $vf1, 0(%0)\n\t"
        "lqc2 $vf2, 0(%1)\n\t"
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
        "sqc2 $vf3, 0(%2)\n\t"
        "sqc2 $vf4, 0(%3)"
        : : "r"(&place), "r"(&ear), "r"(&way), "r"(&distance) : "memory");
        v->doppler_prev = v->doppler_distance;
        v->doppler_distance = distance.w;
        if (BIT_84(v, 30))
            range = (float)(unsigned char)(v->bits_88 >> 24);
        else
            range = (float)sound_system.default_range;
        if (CURVE(v) != 1)
            knee = range / 10.0f;
        else
            knee = range * 0.2f;
        if (CURVE(v) == 1) {
            if (range <= v->doppler_distance) {
                v->attenuation = 0.0f;
            } else if (v->doppler_distance < knee) {
                v->attenuation = 1.0f;
            } else {
                float slope = -1.0f / (range * 0.8f);

                v->attenuation = slope * v->doppler_distance + -slope * range;
                v->attenuation = HELD(v->attenuation, 0.0f, 1.0f);
            }
        } else if (CURVE(v) == 0) {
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
        if (BIT_88(v, 8) && (sound_system.output_mode == 1 || sound_system.output_mode == 2)) {
            float left;
            float right;
            RwMatrix inverse;
            RwMatrix frame;
            RwV3d point __attribute__((aligned(16)));
            ListenerQuads ears;

            if (sound_system.output_mode == 1) {
                float angle;
                float turn;

                ears.eye = LISTENER->eye;
                ears.row0 = LISTENER->row2;
                ears.row1 = LISTENER->row1;
                ears.row2.x = -LISTENER->row0.x;
                ears.row2.y = -LISTENER->row0.y;
                ears.row2.z = -LISTENER->row0.z;
                ears.row2.w = -LISTENER->row0.w;
                COPY_POINT(point, v->position);
                COPY_POINT(frame.right, ears.row0);
                COPY_POINT(frame.up, ears.row1);
                COPY_POINT(frame.at, ears.row2);
                COPY_POINT(frame.pos, ears.eye);
                RwMatrixUpdate(&frame);
                RwMatrixInvert(&inverse, &frame);
                RwV3dTransformPoints(&point, &point, 1, &inverse);
                turn = atan2f(point.z, point.x);
                if (turn > 0.0f)
                    angle = 57.295776f * (6.2831855f - turn);
                else
                    angle = -turn * 57.295776f;
                if (v->surround_angle != -1.0f) {
                    if (v->surround_side) {
                        if ((v->surround_angle >= 270.0f && angle <= 90.0f) || (v->surround_angle <= 90.0f && angle >= 270.0f))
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
                Quad side;
                SET_QUAD(side, LISTENER->row0.x, LISTENER->row0.y, LISTENER->row0.z, 0.5f);
                Quad ahead;
                SET_QUAD(ahead, LISTENER->row2.x, LISTENER->row2.y, LISTENER->row2.z, 1.0f);

                __asm__ __volatile__(
                "lqc2 $vf1, 0(%0)\n\t"
                "lqc2 $vf2, 0(%1)\n\t"
                "vmul.xyz $vf3, $vf1, $vf2\n\t"
                "vaddy.x $vf3, $vf3, $vf3\n\t"
                "vaddz.x $vf3, $vf3, $vf3\n\t"
                "sqc2 $vf3, 0(%0)"
                : : "r"(&side), "r"(&way) : "memory");
                right = sqrtf((*(volatile float *)&side.x + 1.0f) * 0.5f);
                left = sqrtf((1.0f - *(volatile float *)&side.x) * 0.5f);
            }
            v->pan_target[0] = (short)(scaled * left);
            v->pan_target[1] = (short)(scaled * right);
        } else {
            v->pan_target[0] = PAN(scaled * 0.70711f, full);
            v->pan_target[1] = PAN(scaled * 0.70711f, full);
        }
    } else {
        v->attenuation = 1.0f;
        if ((sound_system.output_mode == 1 || sound_system.output_mode == 2) && (v->bits_88 & 1)) {
            float left = 0.5f - v->pan;
            float right;

            if (left < 0.0f)
                left = -left;
            right = v->pan + 0.5f;
            if (right < 0.0f)
                right = -right;
            if (BIT_88(v, 3)) {
                float spread = v->pan_spread;

                float behind = full * (spread + 0.5f);

                v->pan_target[2] = PAN(behind, full);
                v->pan_target[3] = PAN(behind, full);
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
