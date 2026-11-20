/* rumble_envelope 0x1acb90: UNCHECKED (match_check.py: NO MATCH, 7 words differ, ours 191 words, original 191; the
 * envelope level's floats swap f1 and f2; 2026-11-20: was a forced match, its register pin dropped by the owner's
 * rule of 2026-11-19). The forced match's notes: the profile is read through rumble_profile at each case instead
 * of one local pointer (so it reloads per case), the clamps are conditional expressions and the stop block shares
 * one float zero; one register nudge puts the case-4 clamped level in f1.
 * Steps a rumble envelope record one frame (states: 1 start, 6 restart, 2 rise, 3 hold, 4 fall, 5 stop, 7 stopped)
 * and writes the level with rumble_set_level. `state` >= 0 first sets the state. The first record ever passed is
 * kept as the profile of limits and rates (+0x00..+0x24). Dead in retail except for the stop (cinematic mode 1;
 * the port's notes). Written from the disassembly (verified). */
#include "input.h"

/* this file's own gp-relative data (scripts/own_fix.py) */
OWN(0x4102f0, int rumble_profile_set);
OWN(0x4112b0, RumbleEnvelope *rumble_profile);

void rumble_envelope(RumbleEnvelope *env, int state)
{
    for (;;) {
        if (rumble_profile_set == 0) {
            rumble_profile = env;
            rumble_profile_set = 1;
        }
        if (state >= 0)
            env->state = state;
        switch (env->state) {
        case 1:
            env->repeats = 0;
            /* fall through */
        case 6:
            env->level = rumble_profile->profile[0];
            env->hold = rumble_profile->profile[7];
            env->repeat_time = rumble_profile->profile[9];
            if (255.0f <= env->repeats)
                env->repeats = 0;
            env->rate = rumble_profile->profile[1];
            env->state = 2;
            rumble_set_level(env->port, env->level);
            return;
        case 2: {
            float v, r, rate;

            if (rumble_profile->profile[4] <= env->level) {
                state = 3;
                continue;
            }
            r = env->rate;
            v = env->level + r;
            env->level = v;
            env->level = (v < rumble_profile->profile[3]) ? rumble_profile->profile[3]
                        : (rumble_profile->profile[4] < v ? rumble_profile->profile[4] : v);
            rate = r * rumble_profile->profile[2];
            if (!(rate < 255.0f))
                rate = 255.0f;
            env->rate = rate;
            rumble_set_level(env->port, env->level);
            return;
        }
        case 3:
            env->hold = env->hold - 0.033333335f;
            if (env->repeats < rumble_profile->profile[8]) {
                env->repeat_time = env->repeat_time - 0.033333335f;
                if (env->repeat_time <= 0.0f) {
                    env->repeats = env->repeats + 1.0f;
                    state = 6;
                    continue;
                }
            }
            if (env->hold <= 0.0f) {
                env->hold = 0.0f;
                env->rate = rumble_profile->profile[5];
                state = 4;
                continue;
            }
            rumble_set_level(env->port, env->level);
            return;
        case 4: {
            float v, r, rate;
            float lv;

            r = env->rate;
            v = env->level - r;
            env->level = v;
            lv = (v < rumble_profile->profile[3]) ? rumble_profile->profile[3]
               : (rumble_profile->profile[4] < v ? rumble_profile->profile[4] : v);
            env->level = lv;
            if (env->repeats < rumble_profile->profile[8]) {
                env->repeat_time = env->repeat_time - 0.033333335f;
                if (env->repeat_time <= 0.0f) {
                    env->repeats = env->repeats + 1.0f;
                    state = 6;
                    continue;
                }
            } else if (lv <= rumble_profile->profile[3]) {
                state = 5;
                continue;
            }
            rate = r * rumble_profile->profile[6];
            if (!(rate < 255.0f))
                rate = 255.0f;
            env->rate = rate;
            rumble_set_level(env->port, env->level);
            return;
        }
        case 5: {
            float stop = 0.0f;

            env->hold = stop;
            env->repeat_time = stop;
            env->level = stop;
            rumble_set_level(env->port, stop);
            env->state = 7;
            return;
        }
        default:
            return;
        }
    }
}
