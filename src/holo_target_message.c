/* holo_target_message 0x130630: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the case bodies
 * in the original's layout order 1, 0xa, 2, 0x72 with a break and one return 1 after the switch (so the shared
 * return-1 block sits before the epilogue), a HoloTargetData local for --d->hits_left (the data base built once),
 * and default: return 0).
 * A holo target's messages: 1 raise it (from
 * state 0), 2 lower it, 0xa a hit (the last one lowers it and tells the
 * actor it reports to, message 0x62), 0x72 asks "is it hidden" (answer in
 * the request's word). Returns 1 when handled. */
#include "gameplay.h"


int holo_target_message(Actor *actor, int a1, int message, int *data)
{
    HoloTargetData *d = HOLO_TARGET_DATA(actor);

    switch (message) {
    case MSG_START:
        if (ACTOR_STATE(actor) == 0) {
            actor_start_clip(actor, 0x68, 0x806);
            ACTOR_STATE(actor) = message;
        }
        break;
    case MSG_HIT:
        if (ACTOR_STATE(actor) == 2) {
            if (--d->hits_left <= 0) {
                holo_target_lower(actor, 1);
                if (ACTOR_OWNER(actor))
                    actor_send_message(ACTOR_OWNER(actor), actor, 0x62, 0, 0);
            }
        }
        break;
    case MSG_STOP:
        if (ACTOR_STATE(actor) != 0)
            holo_target_lower(actor, 0);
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
