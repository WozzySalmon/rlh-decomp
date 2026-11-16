/* use_broadcast 0x18ffb8: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since the loop over the
 * kinds table is written out as sixteen calls (the original is unrolled)).
 * Sends `message` (no data, no reply) to the triggers and to every actor of the sixteen kinds that can be used;
 * returns how many actors got it. */
#include "actor_update.h"
#include "actor_kind.h"

int use_broadcast(Actor *source, int message)
{
    int count;

    triggers_send(source, message, 0, 0);
    count = send_to_kind(source, message, 0, KIND_CONTAINER, 0);
    count += send_to_kind(source, message, 0, KIND_CCT, 0);
    count += send_to_kind(source, message, 0, KIND_ASSIGN_VO, 0);
    count += send_to_kind(source, message, 0, KIND_EXAMINE, 0);
    count += send_to_kind(source, message, 0, KIND_GOAL, 0);
    count += send_to_kind(source, message, 0, KIND_ACTOR_MOVE, 0);
    count += send_to_kind(source, message, 0, KIND_MOVIE_PLAYER, 0);
    count += send_to_kind(source, message, 0, KIND_RESET_PATROLID, 0);
    count += send_to_kind(source, message, 0, KIND_TIMER, 0);
    count += send_to_kind(source, message, 0, KIND_ACTOR_DELETE, 0);
    count += send_to_kind(source, message, 0, KIND_SET_JOURNAL_ENTRY, 0);
    count += send_to_kind(source, message, 0, KIND_SET_JOURNAL_EMAIL, 0);
    count += send_to_kind(source, message, 0, KIND_MESSAGE_BOX, 0);
    count += send_to_kind(source, message, 0, KIND_PLATFORM, 0);
    count += send_to_kind(source, message, 0, KIND_PLATFORM_SUMMONER, 0);
    count += send_to_kind(source, message, 0, KIND_ARMOR_CHARGER, 0);
    return count;
}
