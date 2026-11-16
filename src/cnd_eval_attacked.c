/* cnd_eval_attacked 0x1c8030: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * one term of the actor-attacked condition: asks `actor` (message 0x5c, with the attacker in the first word of the
 * stack block and the answer in the second) whether it was attacked by `attacker`; returns the answer, 0 when
 * either is missing (inferred from the words and the port's note). */
#include "script.h"

int cnd_eval_attacked(Actor *actor, Actor *attacker)
{
    struct { Actor *attacker; int result; } s;

    s.attacker = attacker;
    s.result = 0;
    if (attacker != 0 && actor != 0)
        actor_send_message(actor, 0, MSG_HEALTH_ATTACKED, (int)&s.attacker, &s.result);
    return s.result;
}
