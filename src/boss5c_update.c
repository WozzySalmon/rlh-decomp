/* boss5c_update 0x10fa50: per-update behaviour of boss 0x5c, run by
 * creature_update with the boss stage. A creature with flag 2 (hidden)
 * restarts the machine. Returns 0 while the state has 0x24000000 (dying,
 * after setting animation rate and root scale to 1.0) and for stages other
 * than 1. Phases of Creature.boss_phase (verified: jump table at 0x3f5a10):
 *  0  turns to the player; then clip 100, phase 1.
 *  1  when the clip is done: clip 95, wait 0.5 s, flags2 bit 4 (shown), 2.
 *  2  turns to the player while the wait runs; then waits 5 to 10 s,
 *     boss5c_mark, phase 3.
 *  3, 4  counts the wait down calling boss5c_attack each update; then clip
 *     11, a 5 s pause, root scale 0, flags2 bit 4 cleared, phase 5.
 *  5  counts the pause down; then idle, state 13, root scale 1.0, no hits
 *     counted, phase 6.
 *  6  returns 0 until three attacks (state 0x8000001 ended) have been seen;
 *     then phase 0 when the player is more than 7.5 away, else clip 1,
 *     phase 7.
 *  7  tint rising, flag 0x80000, flags2 bit 4, 2 s, phase 8.
 *  8  keeps 7.5 away from the player for the 2 s, then clip 1, flags
 *     undone, phase 9.
 *  9  clears the flags and the tint, phase 0.
 * Returns 1 when it handled the update. */
#include "creature_update.h"
#include "path.h"
#include "rand.h"

int boss5c_update(Creature *creature, int stage)
{
    Actor *self = (Actor *)creature;
    RwV3d boss_pos, player_pos, *p;
    int state;

    if (creature->flags & 2) {
        boss5c_hits = 0;
        boss5c_glow_timer = 0.0f;
        boss5c_timer = 0.0f;
        boss5c_pause_timer = 0.0f;
        creature->boss_phase = 0;
    }
    state = creature->state;
    if (state & 0x24000000) {
        creature->anim->root_scale = 1.0f;
        creature->anim->rate = 1.0f;
        return 0;
    }
    if (stage != 1)
        return 0;
    p = creature->attach ? actor_target_position(creature->attach) : &creature->pos;
    boss_pos.x = p->x; boss_pos.y = p->y; boss_pos.z = p->z;
    p = controlled_actor->attach ? actor_target_position(controlled_actor->attach) : &controlled_actor->pos;
    player_pos.x = p->x; player_pos.y = p->y; player_pos.z = p->z;

    switch (creature->boss_phase) {
    case 0:
        if (actor_turn_toward_point(self, &player_pos, 0)) {
            actor_start_clip(self, 100, 18);
            creature->boss_phase = 1;
        }
        return 1;
    case 1:
        if (actor_clip_done(self)) {
            actor_start_clip(self, 95, 17);
            creature->boss_phase = 2;
            boss5c_timer = 0.5f;
            creature->flags2 |= 4;
        }
        return 1;
    case 2:
        if (boss5c_timer > 0.0f) {
            boss5c_timer = boss5c_timer - 0.033333335f;
            actor_turn_at_rate(self, &player_pos, 0, creature->armor->field_10);
            return 1;
        }
        boss5c_timer = rand_float_range(5.0f, 10.0f);
        creature->boss_phase = 3;
        boss5c_mark(creature);
        return 1;
    case 3:
    case 4:
        if (boss5c_timer > 0.0f) {
            boss5c_timer = boss5c_timer - 0.033333335f;
            boss5c_attack(creature);
            return 1;
        }
        actor_start_clip(self, 11, 17);
        creature->boss_phase = 5;
        boss5c_pause_timer = 5.0f;
        creature->anim->root_scale = 0.0f;
        creature->flags2 &= ~4u;
        return 1;
    case 5:
        if (boss5c_pause_timer > 0.0f) {
            boss5c_pause_timer = boss5c_pause_timer - 0.033333335f;
            return 1;
        }
        actor_start_idle(self);
        creature->boss_phase = 6;
        creature->state = 13;
        creature->anim->root_scale = 1.0f;
        boss5c_last_state = 13;
        boss5c_hits = 0;
        return 1;
    case 6:
        state = creature->state;
        if (boss5c_last_state == 0x8000001 && state != boss5c_last_state) {
            boss5c_hits = boss5c_hits + 1;
            if (boss5c_hits >= 3) {
                if (7.5f < vu0_distance(&player_pos, &boss_pos)) {
                    creature->boss_phase = 0;
                    return 1;
                }
                creature->boss_phase = 7;
                actor_start_clip(self, 1, 17);
                boss5c_hits = 0;
                return 1;
            }
        }
        boss5c_last_state = state;
        return 0;
    case 7:
        ACTOR_TINT_RISING(self) = 1;
        creature->flags |= 0x80000;
        creature->flags2 |= 4;
        creature->boss_phase = 8;
        boss5c_glow_timer = 2.0f;
        return 1;
    case 8:
        actor_keep_away(self, &player_pos, 7.5f);
        if (boss5c_glow_timer <= 0.0f) {
            actor_start_clip(self, 1, 17);
            creature->boss_phase = 9;
            creature->flags2 &= ~4u;
            boss5c_glow_timer = 2.0f;
            creature->flags &= ~0x80000u;
            return 1;
        }
        boss5c_glow_timer = boss5c_glow_timer - 0.033333335f;
        return 1;
    case 9:
        creature->flags2 &= ~4u;
        creature->flags &= ~0x80000u;
        ACTOR_TINT_RISING(self) = 0;
        creature->boss_phase = 0;
        return 1;
    default:
        return 1;
    }
}
