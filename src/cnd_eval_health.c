/* cnd_eval_health 0x1c8070: one term of the actor-health condition: asks
 * the actor of script declaration `decl_index` (message 0x81) how its health
 * compares with `value` (a percentage); the answer, 1 when the declaration
 * names no actor, and 0 when value is 0. */
#include "script.h"

int cnd_eval_health(Actor *actor, int decl_index, int value)
{
    struct { Actor *actor; int value; int result; } s;

    s.value = value;
    s.result = 0;
    if (value == 0)
        return s.result;
    s.actor = actor;   /* kept when script_get_actor finds none, as the original's stack slot */
    script_get_actor(decl_index, &s.actor);
    if (s.actor == 0) {
        s.result = 1;
        return s.result;
    }
    actor_send_message(s.actor, 0, 0x81, (int)&s.value, &s.result);
    return s.result;
}
