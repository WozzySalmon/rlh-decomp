/* egg_sack_init 0x12e5a8: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Egg sack init (verified: disassembly): sets the model from the data block's first word, state 1, copies the
 * sack's scale to Actor.model_scale and, while fewer than 32 are registered, appends the sack to egg_sack_table
 * (not yet dropped), counts it as pending and records its height in egg_ground_y. */
#include "egg.h"

void egg_sack_init(Actor *actor)
{
    char *d = (char *)actor + 0x168;
    int n;
    RwV3d *pos;

    actor_change_model(actor, *(int *)d);
    n = egg_sack_count;
    ACTOR_STATE(actor) = 1;
    actor->model_scale = *(float *)(d + 0x20);   /* EggSack.scale */
    if (n < 32) {
        egg_sack_table[n].sack = actor;
        egg_sack_table[n].dropped = 0;
        egg_sack_count = n + 1;
        egg_sacks_pending++;
        if (actor->attach)
            pos = actor_target_position(actor->attach);
        else
            pos = &actor->pos;
        egg_ground_y = pos->y;
    }
}
