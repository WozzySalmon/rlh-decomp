/* egg_sack_message 0x12f740: message 1 drops the pending sacks; 0x72 answers a query in *data: 0 asks whether none are pending, 1 whether all are done (inferred). */
#include "egg.h"

int egg_sack_message(Actor *sack, Actor *sender, int message, int *data)
{
    if (message == 1) {
        if (egg_sacks_pending > 0)
            egg_sacks_drop();
        return 1;
    }
    if (message != 0x72)
        return 0;
    if (*data == 0)
        *data = (egg_sacks_pending == 0);
    else if (*data == 1)
        *data = egg_sacks_done();
    else
        return 0;
    return 1;
}
