/* cnd_eval_item_in_hand 0x1c80d0: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * One item-in-hand term. For a nonzero
 * item, asks the actor (as cnd_eval_actor_state resolves it) with message
 * 0x80 whether it holds that item; the reply is the answer, 0 otherwise
 * (inferred). */
#include "script.h"

int cnd_eval_item_in_hand(Actor *actor, int decl_index, int item)
{
    int query[1];
    int reply[1];
    Actor *who[1];

    query[0] = item;
    reply[0] = 0;
    if (item != 0) {
        who[0] = actor;
        script_get_actor(decl_index, who);
        if (who[0])
            actor_send_message(who[0], 0, 0x80, (int)query, (void *)reply);
    }
    return reply[0];
}
