/* bfg_shot_recoil 0x1066c8: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * BFG state 4 (shotgun recoil). While clip 0x36 plays, nothing; when it is done ejects a shell (model 120, bone 14) and
 * returns to state 0; any other clip returns to state 0 at once (verified: disassembly). */
#include "bfg.h"
#include "gameplay.h"

void bfg_shot_recoil(Actor *actor)
{
    if (actor->anim->clip == 54) {
        if (actor_clip_done(actor)) {
            bfg_eject_shell(actor, 120, 14);
            ACTOR_STATE(actor) = 0;
        }
    } else {
        ACTOR_STATE(actor) = 0;
    }
}
