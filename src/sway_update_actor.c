/* sway_update_actor 0x19f590: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * The update hook of a swaying actor: sways its mesh, runs the actor's previous update hook and counts the tick.
 */
#include "sway.h"

void sway_update_actor(Actor *actor)
{
    SwayRecord *sway = sway_find(actor);

    if (!sway)
        return;
    sway_apply_to_mesh(actor->anim->clump, sway);
    if (sway->hook)
        sway->hook(actor);
    sway->tick++;
}
