/* shooting_range_message 0x130a78: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the cases
 * break to one return 1 after the switch (default returns 0), and case order 1, 2, 0x62, 0x72).
 * Messages: 1 start (timer loaded, state 1), 2 stop (stops every target;
 * the reward if hits/raised reach the pass ratio; state 0), 0x62 a target was
 * hit, 0x72 asks "is it idle". Every case breaks to one return 1 after the
 * switch; the default returns 0 (verified: the original's shared `li v0,1`
 * before the epilogue). */
#include "gameplay.h"

int shooting_range_message(Actor *actor, int a1, int message, int *data)
{
    float *d = (float *)(ACTOR_DATA(actor));
    int i;

    switch (message) {
    case MSG_START:
        ACTOR_STATE(actor) = message;
        d[0x38 / 4] = d[0x14 / 4];
        d[0x3c / 4] = 0.0f;
        break;
    case MSG_STOP:
        i = 0;
        if (range_target_count > 0) {
            do {
                actor_send_message(range_targets[i].actor, actor, MSG_STOP, 0, 0);
                i++;
            } while (i < range_target_count);
        }
        if (d[0x28 / 4] <= (float)((int *)d)[0x44 / 4] / (float)((int *)d)[0x40 / 4])
            range_reward(actor);
        ACTOR_STATE(actor) = 0;
        break;
    case 0x62:
        ((int *)d)[0x44 / 4] = ((int *)d)[0x44 / 4] + 1;
        break;
    case MSG_QUERY_STATE:
        if (data[0] != 1)
            return 0;
        data[0] = (ACTOR_STATE(actor) == 0);
        break;
    default:
        return 0;
    }
    return 1;
}
