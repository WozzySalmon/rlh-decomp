/* cnd_eval_damage_type 0x1c8120: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * one term of the damage-type condition: resolves script declaration `decl_index` to an actor (kept as given when
 * none is found, like cnd_eval_health), asks it message 0x83 with `type` and returns the answer, 0 when there is
 * no actor (inferred from the words and the port's note). */
#include "script.h"

int cnd_eval_damage_type(Actor *actor, int decl_index, int type)
{
    struct { Actor *actor; int type; int result; } s;

    s.actor = actor;
    s.type = type;
    s.result = 0;
    script_get_actor(decl_index, &s.actor);
    if (s.actor != 0)
        actor_send_message(s.actor, 0, 0x83, (int)&s.type, &s.result);
    return s.result;
}
