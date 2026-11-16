/* cnd_eval_health 0x1c8070: byte for byte the original's (match_check.py: MATCH, 2026-11-12, one shared epilogue:
 * an if (value != 0) block and the actor test written if (s.actor != 0) call/else result=1, so the fail path jumps
 * to the single return s.result and the call path jumps past its load).
 * One term of the actor-health condition: asks
 * the actor of script declaration `decl_index` (message 0x81) how its health
 * compares with `value` (a percentage); the answer, 1 when the declaration
 * names no actor, and 0 when value is 0. */
#include "script.h"

int cnd_eval_health(Actor *actor, int decl_index, int value)
{
    /* The three words live on the stack in the original (value +4, result +8,
     * actor +0); the answer comes back through `result`, and the actor is
     * kept when script_get_actor finds none. */
    struct { Actor *actor; int value; int result; } s;

    s.value = value;
    s.result = 0;
    if (value != 0) {
        s.actor = actor;
        script_get_actor(decl_index, &s.actor);
        if (s.actor != 0)
            actor_send_message(s.actor, 0, MSG_HEALTH_BELOW, (int)&s.value, &s.result);
        else
            s.result = 1;
    }
    return s.result;
}
