/* girder_update 0x1b35f8: a girder waits for its trigger, then starts to
 * fall; each update of the fall steps it until it has landed. */
#include "girder.h"
#include "trigger.h"

void girder_update(Actor *actor)
{
    GirderData *g = GIRDER_DATA(actor);

    if (g->state == 0) {
        if (trigger_get(g->trigger)) {
            girder_start_fall(actor);
            g->state = 1;
        }
    } else if (g->state == 1) {
        if (girder_fall_step(actor))
            g->state = 2;
        girder_falling = 0;
    }
}
