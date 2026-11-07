/* cnd_eval_actor_state 0x1c7fb8: one actor-state term. State -1 is false.
 * Else the actor (declared index, or `actor` for -1) is asked with message
 * 0x72 whether it is in `state`, and its reply is the answer; with no such
 * actor the answer is whether `state` is 0 (inferred). */
#include "script.h"

int cnd_eval_actor_state(Actor *actor, int decl_index, int state)
{
    int answer[1];
    Actor *who[1];

    answer[0] = 0;
    if (state == -1)
        return answer[0];
    who[0] = actor;
    script_get_actor(decl_index, who);
    if (who[0]) {
        answer[0] = state;
        actor_send_message(who[0], 0, 0x72, (int)answer, 0);
    } else if (state == 0) {
        answer[0] = 1;
    }
    return answer[0];
}
