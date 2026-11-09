/* boss58_update 0x10ad98: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Per-update behaviour of boss 0x58, run by creature_update with the boss
 * stage. A creature with flag 2 or a changed stage (compared with the shared
 * boss57_last_stage word) resets boss_phase and the saved point's x, arms
 * the boss (boss58_arm) when flag 2 is set, and records the stage (verified).
 * Sets the animation rate to 1.0, then stage 1 runs the hide phase and
 * stage 3 the attack phase, returning what they return; other stages
 * return 0 (verified). Open: why the original lists the cases 0 and 2 on their own. */
#include "creature_update.h"

OWN(0x40f560, int boss57_last_stage);
OWN(0x40f590, float boss58_point_x);

int boss58_update(Creature *creature, int stage)
{
    int *block = &creature->template_model;     /* the data block at +0x168; its word 60 is boss_phase */

    if ((creature->flags & 2) || boss57_last_stage != stage) {
        block[60] = 0;
        boss58_point_x = 0.0f;
        if (creature->flags & 2)
            boss58_arm(creature);
        boss57_last_stage = stage;
    }
    creature->anim->rate = 1.0f;
    switch (stage) {
    case 0:
        return 0;
    case 1:
        return boss58_phase_hide(creature);
    case 2:
        return 0;
    case 3:
        return boss58_phase_attack(creature);
    default:
        return 0;
    }
}
