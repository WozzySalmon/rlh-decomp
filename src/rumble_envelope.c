/* rumble_envelope 0x1acb90: steps a rumble envelope record one frame (states: 1 start, 6 restart, 2 rise, 3 hold, 4 fall, 5 stop, 7 stopped) and writes the level with rumble_set_level. `state` >= 0 first sets the state. The first record ever passed is kept as the profile of limits and rates (+0x00..+0x24). Dead in retail except for the stop (cinematic mode 1; the port's notes). Written from the disassembly (verified). */
#include "input.h"

void rumble_envelope(RumbleEnvelope *env, int state)
{
    RumbleEnvelope *p;
    float v, r;

    for (;;) {
        if (rumble_profile_set == 0) {
            rumble_profile = env;
            rumble_profile_set = 1;
        }
        if (state >= 0)
            env->state = state;
        p = rumble_profile;
        switch (env->state) {
        case 1:
            env->repeats = 0;
            /* fall through */
        case 6:
            env->level = p->profile[0];
            env->hold = p->profile[7];
            env->repeat_time = p->profile[9];
            if (255.0f <= env->repeats)
                env->repeats = 0;
            env->rate = p->profile[1];
            env->state = 2;
            rumble_set_level(env->port, env->level);
            return;
        case 2:
            if (p->profile[4] <= env->level) {
                state = 3;
                continue;
            }
            r = env->rate;
            v = env->level + r;
            env->level = v;
            if (v < p->profile[3])
                env->level = p->profile[3];
            else
                env->level = (p->profile[4] < v) ? p->profile[4] : v;
            v = r * p->profile[2];
            if (!(v < 255.0f))
                v = 255.0f;
            env->rate = v;
            rumble_set_level(env->port, env->level);
            return;
        case 3:
            env->hold = env->hold - 0.033333335f;
            if (env->repeats < p->profile[8]) {
                env->repeat_time = env->repeat_time - 0.033333335f;
                if (env->repeat_time <= 0.0f) {
                    env->repeats = env->repeats + 1.0f;
                    state = 6;
                    continue;
                }
            }
            if (env->hold <= 0.0f) {
                env->hold = 0.0f;
                env->rate = p->profile[5];
                state = 4;
                continue;
            }
            rumble_set_level(env->port, env->level);
            return;
        case 4:
            r = env->rate;
            v = env->level - r;
            env->level = v;
            if (!(v < p->profile[3]))
                v = (p->profile[4] < v) ? p->profile[4] : v;
            else
                v = p->profile[3];
            env->level = v;
            if (env->repeats < p->profile[8]) {
                env->repeat_time = env->repeat_time - 0.033333335f;
                if (env->repeat_time <= 0.0f) {
                    env->repeats = env->repeats + 1.0f;
                    state = 6;
                    continue;
                }
            } else if (v <= p->profile[3]) {
                state = 5;
                continue;
            }
            v = r * p->profile[6];
            if (!(v < 255.0f))
                v = 255.0f;
            env->rate = v;
            rumble_set_level(env->port, env->level);
            return;
        case 5:
            env->hold = 0;
            env->repeat_time = 0;
            env->level = 0;
            rumble_set_level(env->port, 0);
            env->state = 7;
            return;
        default:
            return;
        }
    }
}
