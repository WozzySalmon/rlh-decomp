/* shooting_range_message 0x130a78: messages: 1 start (timer loaded, state
 * 1), 2 stop (stops every target; the reward if hits/raised reach the pass
 * ratio; state 0), 0x62 a target was hit, 0x72 asks "is it idle". */
#include "gameplay.h"

int shooting_range_message(Actor *actor, int a1, int message, int *data)
{
    float *d = (float *)((char *)actor + 0x168);
    int i;

    switch (message) {
    case 1:
        ACTOR_STATE(actor) = message;
        d[0x38 / 4] = d[0x14 / 4];
        d[0x3c / 4] = 0.0f;
        return 1;
    case 2:
        i = 0;
        if (range_target_count > 0) {
            do {
                actor_send_message(range_targets[i].actor, actor, 2, 0, 0);
                i++;
            } while (i < range_target_count);
        }
        if (d[0x28 / 4] <= (float)((int *)d)[0x44 / 4] / (float)((int *)d)[0x40 / 4])
            range_reward(actor);
        ACTOR_STATE(actor) = 0;
        return 1;
    case 0x62:
        ((int *)d)[0x44 / 4] = ((int *)d)[0x44 / 4] + 1;
        return 1;
    case 0x72:
        if (data[0] != 1)
            return 0;
        data[0] = (ACTOR_STATE(actor) == 0);
        return 1;
    }
    return 0;
}
