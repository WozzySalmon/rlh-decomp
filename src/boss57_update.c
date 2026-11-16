/* boss57_update 0x1094b8: byte for byte the original's (match_check.py: MATCH, 2026-11-13, the data block base in
 * a local, OWN for the two globals the original reaches gp-relative, the stage bodies as goto labels and a second
 * scale variable (it keeps them in $f21 and $f20)).
 * per-update behaviour of boss 0x57, run by
 * creature_update with the boss stage. Sets its animation rate to 1.0;
 * while the state has CREATURE_STATE_DEAD_MASK (dying) it also sets the root scale
 * to 1.0 and returns 0.
 * Finds the ambush point once (clearing boss57_state_flag) and arms the
 * boss (its weapon). Stage 2 runs the gun phase, 3 the melee phase (on
 * entry it stores the scaled travel offsets of clips 148 and 146 in the
 * globals); a stage change sets Creature.boss_phase to 15. Stages 0 and 1
 * only record the stage and return 0; stages below 0 and above 3 return 1
 * without a phase (verified).
 * The stage's three bodies are labels after the test tree, as the original
 * has them (GCC 2.9 emits an if's body inline, so only gotos give its
 * order), and the two scale reads are two variables: the original keeps
 * the first in $f21 and the second in $f20. */
#include "creature_update.h"

OWN(0x40f560, int boss57_last_stage);
OWN(0x40f568, Actor *boss_ambush_actor);

int boss57_update(Creature *creature, int stage)
{
    int *block = &creature->template_model;     /* the data block at +0x168; its word 60 is boss_phase */
    RwV3d scaled;                               /* the falls' travel scaled by the model scale (the original also stores it here) */
    RwV3d offset;                               /* creature_clip_travel_offset's result */
    float scale;
    float scale2;

    creature->anim->rate = 1.0f;
    if (creature->state & CREATURE_STATE_DEAD_MASK) {
        creature->anim->root_scale = 1.0f;
        return 0;
    }
    if (!boss_ambush_actor) {
        boss57_state_flag = 0;
        boss_find_ambush();
    }
    if (!boss57_weapon)
        boss57_arm(creature);
    if (stage == 2)
        goto gun;
    if (stage < 3)
        goto low;
    if (stage == 3)
        goto melee;
    return 1;

low:
    if (stage < 0)
        return 1;
    boss57_last_stage = stage;
    return 0;

gun:
    if (boss57_last_stage != stage) {
        block[60] = 15;
        boss57_last_stage = stage;
    }
    boss57_gun_phase(creature);
    return 1;

melee:
    if (boss57_last_stage != stage) {
        scale = creature->model_scale;
        creature_clip_travel_offset(&offset, creature->anim, 148);
        scaled.x = scale * offset.x;
        scaled.y = scale * offset.y;
        scaled.z = scale * offset.z;
        boss57_clip148_offset.x = scaled.x;
        boss57_clip148_offset.y = scaled.y;
        boss57_clip148_offset.z = scaled.z;
        scale2 = creature->model_scale;
        creature_clip_travel_offset(&offset, creature->anim, 146);
        block[60] = 15;
        scaled.x = scale2 * offset.x;
        scaled.y = scale2 * offset.y;
        scaled.z = scale2 * offset.z;
        boss57_clip146_offset.x = scaled.x;
        boss57_clip146_offset.y = scaled.y;
        boss57_clip146_offset.z = scaled.z;
        boss57_last_stage = stage;
    }
    boss57_melee_phase(creature);
    return 1;
}
