/* boss57_update 0x1094b8: per-update behaviour of boss 0x57, run by
 * creature_update with the boss stage. Sets its animation rate to 1.0;
 * while state bits 0x24000000 (dying) are set it also sets the root scale
 * to 1.0 and returns 0.
 * Finds the ambush point once (clearing boss57_state_flag) and arms the
 * boss (its weapon). Stage 2 runs the gun phase, 3 the melee phase (on
 * entry it stores the scaled travel offsets of clips 148 and 146 in the
 * globals); a stage change sets Creature.boss_phase to 15. Stages 0 and 1
 * only record the stage and return 0; stages below 0 and above 3 return 1
 * without a phase (verified). */
#include "creature_update.h"

int boss57_update(Creature *creature, int stage)
{
    AnimState *anim = creature->anim;
    RwV3d offset;
    float scale;

    anim->rate = 1.0f;
    if (creature->state & 0x24000000) {
        anim->root_scale = 1.0f;
        return 0;
    }
    if (!boss_ambush_actor) {
        boss57_state_flag = 0;
        boss_find_ambush();
    }
    if (!boss57_weapon)
        boss57_arm(creature);
    if (stage == 2) {
        if (boss57_last_stage != stage) {
            creature->boss_phase = 15;
            boss57_last_stage = stage;
        }
        boss57_gun_phase(creature);
        return 1;
    }
    if (stage < 3) {
        if (stage < 0)
            return 1;
        boss57_last_stage = stage;
        return 0;
    }
    if (stage != 3)
        return 1;
    if (boss57_last_stage != stage) {
        scale = creature->model_scale;
        creature_clip_travel_offset(&offset, creature->anim, 148);
        boss57_clip148_offset.x = scale * offset.x;
        boss57_clip148_offset.y = scale * offset.y;
        boss57_clip148_offset.z = scale * offset.z;
        scale = creature->model_scale;
        creature_clip_travel_offset(&offset, creature->anim, 146);
        creature->boss_phase = 15;
        boss57_clip146_offset.x = scale * offset.x;
        boss57_clip146_offset.y = scale * offset.y;
        boss57_clip146_offset.z = scale * offset.z;
        boss57_last_stage = stage;
    }
    boss57_melee_phase(creature);
    return 1;
}
