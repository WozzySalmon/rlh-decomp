/* girder_update 0x1b35f8: byte for byte the original's (match_check.py: MATCH, 2026-11-15, since the state test is
 * a switch (a compare tree: beq 0, then beq 1) and girder_falling is the file's own gp-relative word (OWN)).
 * A girder waits for its trigger, then starts to
 * fall; each update of the fall steps it until it has landed. */
#include "girder.h"
#include "trigger.h"

OWN(0x410448, int girder_falling);   /* girder.h names it */

void girder_update(Actor *actor)
{
    GirderData *g = GIRDER_DATA(actor);

    switch (g->state) {
    case 0:
        if (trigger_get(g->trigger)) {
            girder_start_fall(actor);
            g->state = 1;
        }
        break;
    case 1:
        if (girder_fall_step(actor))
            g->state = 2;
        girder_falling = 0;
        break;
    }
}
