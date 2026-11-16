/* egg_spawner_message 0x12e440: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Egg spawner messages (verified: disassembly; roles inferred). Message 1 starts the egg spawning unless it is
 * finished: the manager state becomes running and the launch count the spawner's data word at +0x20, at most 32.
 * Message 0x72 answers a query in *data: 0 asks whether spawning is finished, 1 whether it is idle (else returns
 * 0). */
#include "egg.h"

OWN(0x40f6d4, int egg_launch_count);    /* launch slots in use this run */
OWN(0x40f6d8, int egg_manager_state);   /* EGG_MANAGER_* */

int egg_spawner_message(Actor *spawner, Actor *sender, int message, int *data)
{
    int *d = (int *)(ACTOR_DATA(spawner));
    int count;

    switch (message) {
    case MSG_START:
        if (egg_manager_state != EGG_MANAGER_DONE) {
            count = d[0x20 / 4];
            egg_manager_state = EGG_MANAGER_RUNNING;
            if (count > 32)
                count = 32;
            egg_launch_count = count;
        }
        break;
    case MSG_QUERY_STATE:
        switch (*data) {
        case 0:
            *data = egg_manager_state == EGG_MANAGER_DONE;
            break;
        case 1:
            *data = egg_manager_state == EGG_MANAGER_IDLE;
            break;
        default:
            return 0;
        }
        break;
    default:
        return 0;
    }
    return 1;
}
