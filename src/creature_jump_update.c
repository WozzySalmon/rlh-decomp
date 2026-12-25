/* creature_jump_update 0x117100: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the three
 * position updates read the record's velocity through a local pointer v = &rec->velocity (the x read folds to
 * 32(s0), the y and z reads keep the base addiu v0,s0,32)).
 * One update of a creature in its jump.
 * Refreshes the record's floor height when the creature is above it,
 * pulls the velocity's y down by gravity / 900, moves the position by the
 * velocity; at or below the floor it lands (creature_jump_land). Else, if
 * the record has a roll, turns it back toward 0 in proportion to how far
 * above the floor it still is (180 x height over the take-off height) with
 * actor_rotate_z, and moves the body to the new point (verified). */
#include "creature.h"
#include "collision.h"
#include "player.h"
#include "creature_update.h"

void creature_jump_update(Creature *creature)
{
    Actor *actor = (Actor *)creature;
    JumpRecord *rec = (JumpRecord *)creature->state_data;
    RwV3d pos, probe, *p, *v;
    float fraction;

    p = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    pos.x = p->x; pos.y = p->y; pos.z = p->z;
    if (!rec)
        return;
    if (rec->floor_y < pos.y) {
        probe.x = pos.x; probe.y = pos.y; probe.z = pos.z;
        rec->floor_y = collision_floor_height_below(&probe, 0, 10.0f);
    }
    rec->velocity.y = rec->velocity.y - rec->gravity * (1.0f / 30.0f) * (1.0f / 30.0f);
    v = &rec->velocity;
    pos.x = pos.x + v->x;
    pos.y = pos.y + v->y;
    pos.z = pos.z + v->z;
    if (pos.y <= rec->floor_y) {
        creature_jump_land(creature);
        return;
    }
    if (rec->roll != 0.0f) {
        fraction = (pos.y - rec->floor_y) * 180.0f / (rec->start_y - rec->floor_y);
        actor_rotate_z(actor, (int)((fraction - rec->roll) * 2048.0f / 360.0f));
        rec->roll = fraction;
    }
    actor_set_body_position(actor, &pos);
}
