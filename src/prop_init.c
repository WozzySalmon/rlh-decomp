/* prop_init 0x12c518: UNCHECKED (match_check.py: NO MATCH, 16 words differ, ours 48 words, original 49; the original does not fill the branch delay slot of the last test and schedules the profile stores after the float constant; ours fills it and orders the stores differently).
 * Starts a prop (verified: disassembly): unless its clear-body word is set, clears the top flag nibble and class bit
 * 0x20; sets its model unless it is 552; state 0; adds the vertex sway when word 11 is set; with word 17 set marks
 * class 0x40 and sets the turn angle and target to -720 degrees, the rate to 0 and clears turning and the sound flag.
 * */
#include "gameplay.h"

void prop_init(Actor *actor)
{
    PropData *p = (PropData *)((char *)actor + 0x168);
    int *words = (int *)p;   /* words 11 (+0x2c) and 17 (+0x44) are open in PropData */

    if (p->clear_body_flag == 0) {
        actor->flags &= 0x0fffffff;
        actor->class_flags &= ~0x20;
    }
    if (ACTOR_FIELD(actor, int, 0x168) != 552)
        actor_change_model(actor, ACTOR_FIELD(actor, int, 0x168));
    ACTOR_STATE(actor) = 0;
    if (words[11] != 0)
        world_add_sway(actor);
    if (words[17] == 0)
        return;
    actor->class_flags |= 0x40;
    p->sound_on = 0;
    p->turn_angle = -720.0f;
    p->turn_target = -720.0f;
    p->turn_rate = 0.0f;
    p->turning = 0;
}
