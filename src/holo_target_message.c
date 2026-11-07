/* holo_target_message 0x130630: a holo target's messages: 1 raise it (from
 * state 0), 2 lower it, 0xa a hit (the last one lowers it and tells the
 * actor it reports to, message 0x62), 0x72 asks "is it hidden" (answer in
 * the request's word). Returns 1 when handled. */
#include "gameplay.h"

void holo_target_lower(Actor *actor, int hit);

int holo_target_message(Actor *actor, int a1, int message, int *data)
{
    int *hits_left = (int *)((char *)actor + 0x168 + 0x2c);

    switch (message) {
    case 1:
        if (ACTOR_STATE(actor) == 0) {
            actor_start_clip(actor, 0x68, 0x806);
            ACTOR_STATE(actor) = message;
        }
        return 1;
    case 2:
        if (ACTOR_STATE(actor) != 0)
            holo_target_lower(actor, 0);
        return 1;
    case 0xa:
        if (ACTOR_STATE(actor) == 2) {
            *hits_left = *hits_left - 1;
            if (*hits_left <= 0) {
                holo_target_lower(actor, 1);
                if (ACTOR_OWNER(actor))
                    actor_send_message(ACTOR_OWNER(actor), actor, 0x62, 0, 0);
            }
        }
        return 1;
    case 0x72:
        if (data[0] != 1)
            return 0;
        data[0] = (ACTOR_STATE(actor) == 0);
        return 1;
    }
    return 0;
}
