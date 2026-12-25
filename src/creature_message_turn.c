/* creature_message_turn 0x11ed38: byte for byte the original's (match_check.py: MATCH, 2026-12-25, since the zero
 * velocity is copied by vec3_from_floats, as the matrix rows are elsewhere).
 * a turn command (message direction bits): stops its velocity, sets
 * CREATURE_STATE_IDLE, then by the bits: 0x10 CREATURE_STATE_TURN and a
 * turn of the armour record's +0x10 degrees (a float), 0x20
 * CREATURE_STATE_TURN_BACK and the same turn negated (it overrides 0x10);
 * then 8 CREATURE_STATE_WALK, else 2 CREATURE_STATE_RUN_CLIP, else 4
 * CREATURE_STATE_WALK_CLIP, each replacing the state set so far. A nonzero
 * turn rotates the actor about y by that many degrees (2048 steps to 360).
 * (inferred: roles; verified: the branches and constants) */
#include "creature.h"
#include "player.h"

void creature_message_turn(Creature *creature, int direction)
{
    RwV3d zero;
    float turn;

    zero.x = 0.0f;
    zero.y = 0.0f;
    zero.z = 0.0f;
    vec3_from_floats(&creature->velocity, &zero.x);
    turn = 0.0f;
    creature->state = CREATURE_STATE_IDLE;
    if (direction & 0x10) {
        creature->state = CREATURE_STATE_TURN;
        turn = ACTOR_ARMOR(creature)->turn_rate;
    }
    if (direction & 0x20) {
        creature->state = CREATURE_STATE_TURN_BACK;
        turn = -ACTOR_ARMOR(creature)->turn_rate;
    }
    if (direction & 8)
        creature->state = CREATURE_STATE_WALK;
    else if (direction & 2)
        creature->state = CREATURE_STATE_RUN_CLIP;
    else if (direction & 4)
        creature->state = CREATURE_STATE_WALK_CLIP;
    if (turn != 0.0f)
        actor_rotate_y((Actor *)creature, (int)(turn * 2048.0f / 360.0f));
}
