/* boss_bfg_behaviour 0x10f058: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Per-update behaviour of the BFG boss (model group 0x5b). With the dying
 * state bits (CREATURE_STATE_DEAD_MASK) it sets the animation's rate and root scale to 1.0
 * and returns 0. On its first update (verified) it attaches its part, picks
 * the nearest target and finds its shield, and stores 0.03 at creature +0x2ac
 * (role open). When the stage differs from the one it last ran, it clears
 * Creature.boss_phase (reached through the data block at +0x168, as the
 * original does) and remembers the stage. Stages 1, 2 and 3 run
 * boss_bfg_phase1, 2 and 3 and return their result; others return 0
 * (verified). */
#include "creature_update.h"

OWN(0x40f5ac, int boss_bfg_started);
OWN(0x40f560, int boss57_last_stage);

int boss_bfg_behaviour(Creature *creature, int stage)
{
    char *data = ACTOR_DATA(creature);

    if (creature->state & CREATURE_STATE_DEAD_MASK) {
        creature->anim->rate = 1.0f;
        creature->anim->root_scale = 1.0f;
        return 0;
    }
    if (!boss_bfg_started) {
        boss_bfg_attach_part(creature);
        boss_pick_nearest_target(creature);
        boss_find_shield(creature);
        boss_bfg_started = 1;
        *(float *)((char *)creature + 0x2ac) = 0.03f;
    }
    if (stage != boss57_last_stage) {
        *(int *)((char *)data + (int)&((Creature *)0)->boss_phase - 0x168) = 0;
        boss57_last_stage = stage;
    }
    switch (stage) {
    case 1:
        return boss_bfg_phase1(creature);
    case 2:
        return boss_bfg_phase2(creature);
    case 3:
        return boss_bfg_phase3(creature);
    }
    return 0;
}
