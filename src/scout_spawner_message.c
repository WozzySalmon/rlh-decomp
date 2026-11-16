/* scout_spawner_message 0x12c3e0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the answer in a
 * named local assigned the && expression (not stored straight from it): it and the reply word land in v1/a1 as the
 * original's, and the && gives the branch with v=0 and the movn).
 * Message 1 starts the spawner, 2 stops it, 0x72 answers (data = 1) whether it may be counted: 1 only when stopped and with no pods alive; others are not handled.
 * The answer is asked in "data" as a 1 and written back in place (verified: the words). */
#include "scout.h"

int scout_spawner_message(Actor *actor, Actor *sender, int message, void *data, void *reply)
{
    ScoutSpawnerData *d = SCOUT_SPAWNER_DATA(actor);
    int *word = (int *)data;
    int answer;

    switch (message) {
    case MSG_START:
        d->running = message;
        d->released = 0;
        break;
    case MSG_STOP:
        d->running = 0;
        break;
    case MSG_QUERY_STATE:
        if (*word == 1) {
            answer = d->running == 0 && d->pods_live == 0;
            *word = answer;
            break;
        }
        return 0;
    default:
        return 0;
    }
    return 1;
}
