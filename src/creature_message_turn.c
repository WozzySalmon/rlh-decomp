/* creature_message_turn 0x11ed38: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since the
 * zero-vector copy keeps the original's schedule once the y store and the zero.z read are volatile: the y store
 * stays ahead of the state store, the third copy reloads zero.z into f0 after them, and the direction test and sd
 * ra land where the original has them).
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
    RwV3d *velocity;
    float turn;

    velocity = &((Actor *)creature)->velocity;
    zero.x = 0.0f;
    zero.z = 0.0f;
    zero.y = 0.0f;
    velocity->x = zero.x;
    /* nudge: the original's y store keeps its place, before the state store and
     * ahead of the zero.z load and its store, where the scheduler otherwise moves
     * it into the branch's delay slot. A volatile store writes the same word. */
    *(volatile float *)&velocity->y = zero.y;
    turn = zero.x;
    creature->state = CREATURE_STATE_IDLE;
    /* nudge: the original reloads zero.z for the third copy instead of reusing the
     * register the first load of zero.x left; the compiler otherwise folds all three
     * into one constant. A volatile read writes nothing. */
    velocity->z = *(volatile float *)&zero.z;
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
