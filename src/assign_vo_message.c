/* assign_vo_message 0x1005d0: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Message handler of the assign-voice-over entity: message 0x29 (fire)
 * runs assign_vo_fire and returns 1; message 0x88 (136) asks whether the queried value *data equals one of its
 * three values and stores 1 in *reply if so, returning 1 either way; every other message goes to
 * scriptent_use_message (verified: disassembly; the query's role is inferred). */
#include "scriptent.h"
#include "gameplay.h"

int assign_vo_message(Actor *actor, int a1, int message, int *data, int *reply)
{
    AssignVoData *d = (AssignVoData *)ACTOR_DATA(actor);

    if (message == 41) {
        assign_vo_fire(actor);
        return 1;
    }
    if (message == 136) {
        int query = *data;

        if (d->values[0] == query || d->values[1] == query || d->values[2] == query)
            *reply = 1;
        return 1;
    }
    return scriptent_use_message(actor, a1, message, data, reply);
}
