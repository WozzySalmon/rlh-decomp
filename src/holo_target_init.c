/* holo_target_init 0x1304a0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Holo target init (verified: disassembly): state 0, the model from the data block's +0x00, then clip 104 with mode 2050
 * (tail call to actor_start_clip; the roles of the clip and mode are inferred). */
#include "gameplay.h"

void holo_target_init(Actor *actor)
{
    HoloTargetData *d = HOLO_TARGET_DATA(actor);

    ACTOR_STATE(actor) = 0;
    actor_change_model(actor, d->model);
    actor_start_clip(actor, 104, 2050);
}
