/* cnd_eval_actor_state 0x1c7fb8: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the -1
 * case skips the block and falls to the shared final return, while the send and not-zero cases return in place).
 * One actor-state term. State -1 is false.
 * Else the actor (declared index, or `actor` for -1) is asked with message
 * 0x72 whether it is in `state`, and its reply is the answer; with no such
 * actor the answer is whether `state` is 0 (inferred). */
#include "script.h"

int cnd_eval_actor_state(Actor *actor, int decl_index, int state)
{
    int answer[1];       /* the message's reply slot, and the result */
    Actor *who[1];       /* script_get_actor's out: the actor it found, 0 none */

    answer[0] = 0;
    if (state != -1) {
        who[0] = actor;
        script_get_actor(decl_index, who);
        if (who[0]) {
            answer[0] = state;
            actor_send_message(who[0], 0, MSG_QUERY_STATE, (int)answer, 0);
            return answer[0];
        }
        if (state == 0)
            answer[0] = 1;
        else
            return answer[0];
    }   /* state -1 leaves the answer 0 and falls to the return below */
    return answer[0];
}
