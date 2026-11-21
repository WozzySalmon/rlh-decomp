/* sound_occlusion_update 0x15de38: byte for byte the original's (match_check.py: MATCH, 2026-11-21, since each
 * fade arm writes its own bits and target and cc1 merges the two copies).
 * Every occlusion_interval updates asks the tester whether the voice is hidden,
 * and starts a fade of its occlusion gain (flag 0x8000) to the tester's gain, or back to 1.0 when it clears; a
 * state-4 voice fades, any other jumps; steps the fade one tick; counts the update.
 * Each arm writes the fade's stores with its own bits and target; cc1 merges the two copies. */
#include "rlh.h"

/* The occlusion tester the voice is tested with, reached gp-relative here (verified: lw -29804(gp)). */
OWN(0x40fb04, int (*sound_occlusion_test)(RwV3d *, RwV3d *, float *));

#include "sound.h"

/* The fade length, read for occlusion_left as a two-byte record: the original's load is one HImode
 * load with no alias set, so it cannot pass the bits_88 store and stays above the other stores
 * (verified: a plain unsigned short load gets the short alias set, passes that store and comes out
 * four words later). The two bytes are the same value. */
typedef struct { unsigned short ticks; } FadeRecord;

void sound_occlusion_update(SoundVoice *v)
{
    unsigned int count;
    float target;
    long long old;
    unsigned short flags;

    if (v == 0)
        return;
    if ((sound_system.flags >> 8) & 1) {
        float gain;
        SoundSystem *ss = &sound_system;

        count = v->update_count;
        if ((count % ss->occlusion_interval) == 0) {
            gain = 0.0f;
            if (sound_occlusion_test(&sound_listener_position, &v->position, &gain)) {
                if (v->state != 4) {
                    *((long long *) (&v->bits_88)) |= 0x200;
                    v->occlusion_gain = gain;
                    goto fade_step;
                }
                old = *((long long *) (&v->bits_88));
                if (((int) (old >> 9)) & 1) {
                    goto fade_step;
                }
                /* The fade's stores belong to the arm that picked its target and bits. */
                {
                    long long bits;

                    flags = v->flags;
                    bits = old | 0x200;
                    target = gain;
                    v->flags = flags | 0x8000;
                    *((long long *) (&v->bits_88)) = bits;
                    v->occlusion_total = ss->occlusion_fade;
                    *(FadeRecord *) &v->occlusion_left = *(FadeRecord *) &ss->occlusion_fade;
                    v->occlusion_to = target;
                    v->occlusion_from = v->occlusion_gain;
                }
            } else {
                old = *((long long *) (&v->bits_88));
                if (((unsigned) (((int) (old >> 9)) & 1)) != 1) {
                    goto fade_step;
                }
                {
                    long long bits;

                    flags = v->flags;
                    bits = old & (~0x200);
                    target = 1.0f;
                    v->flags = flags | 0x8000;
                    *((long long *) (&v->bits_88)) = bits;
                    v->occlusion_total = ss->occlusion_fade;
                    *(FadeRecord *) &v->occlusion_left = *(FadeRecord *) &ss->occlusion_fade;
                    v->occlusion_to = target;
                    v->occlusion_from = v->occlusion_gain;
                }
            }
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
            t = ((float) v->occlusion_left) / ((float) ((short) v->occlusion_total));
        }
        v->occlusion_left = left - sound_system.tick;
        v->occlusion_gain = (v->occlusion_from * t) + (v->occlusion_to * (1.0f - t));
    }
    v->update_count = count + 1;
}
