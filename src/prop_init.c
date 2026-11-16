/* prop_init 0x12c518: byte for byte the original's (match_check.py: MATCH, 2026-11-09).
 * Starts a prop (verified: disassembly): unless its clear-body word is set, clears the top flag nibble and class bit
 * 0x20; sets its model unless it is 552; state 0; adds the vertex sway when its sway word is set; when its
 * class_flag_40 word is set marks class 0x40. Then, whether that word is set or not, the sound flag is cleared, the
 * turn angle and target are set to -720 degrees and the rate and turning are 0 (verified: the branch at +0x80 skips
 * only the class bit).
 * */
#include "gameplay.h"

void prop_init(Actor *actor)
{
    PropData *p = (PropData *)(ACTOR_DATA(actor));

    if (p->clear_body_flag == 0) {
        actor->flags &= 0x0fffffff;
        actor->class_flags &= ~0x20;
    }
    if (ACTOR_FIELD(actor, int, 0x168) != 552)
        actor_change_model(actor, ACTOR_FIELD(actor, int, 0x168));
    ACTOR_STATE(actor) = 0;
    if (p->sway != 0)
        world_add_sway(actor);
    if (p->class_flag_40 != 0)
        actor->class_flags |= 0x40;
    p->turn_target = -720.0f;
    p->turn_angle = -720.0f;
    p->turn_rate = 0.0f;
    p->turning = 0;
    p->sound_on = 0;
}
