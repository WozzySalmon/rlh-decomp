/* creature_ambush_wait 0x11a848: a creature lying in ambush
 * (CREATURE_STATE_AMBUSH_COVER and CREATURE_STATE_AMBUSH_BEHIND; others turn
 * to their move target and idle). It sets the player as its target and asks
 * for the centre point (message 126) of itself (A) and of the target (B),
 * moves A half the creature's radius along its heading and sees whether B is
 * in sight: nearer than the creature's sight range (field_194), no world
 * wall between (collision_line_hits_world) and no actor blocking
 * (actor_segment_clear). Seen, or nearer than the ambush point's sight
 * range, it attacks (creature_attack_target) unless in
 * CREATURE_STATE_AMBUSH_BEHIND, which attacks only when the player faces
 * roughly along the line (dot of the unit direction A to B with the
 * player's forward above 0.707).
 * In CREATURE_STATE_AMBUSH_COVER with its timer (Creature.field_250) run out
 * and no wall between its move target and B within range and flags2 bit
 * 0x100 clear, it
 * rises to CREATURE_STATE_COVER_SHOOT (phase 0); otherwise it turns
 * towards the point one unit from A in the direction perpendicular to A's
 * move target, on the side the player is on, and idles when turned. */
#include "creature_update.h"
#include "collision.h"
#include "world.h"
#include "path.h"
#include "camera_actor.h"
#include "system.h"

static RwV3d *forward_of(Actor *actor)
{
    return actor->attach ? &path_point_position(actor->attach)->at : &actor->forward;
}

void creature_ambush_wait(Creature *creature)
{
    Actor *self = (Actor *)creature;
    AmbushPointData *point;
    RwV3d dir, perp, tmp, *p;
    float distance, range, offset;
    RwV3d a, b;
    int seen;

    creature->target = controlled_actor;
    actor_send_message(self, self, MSG_AIM_POINT, (int)&a, 0);
    actor_send_message(creature->target, self, MSG_AIM_POINT, (int)&b, 0);
    distance = vu0_distance(&a, &b);
    point = AMBUSH_POINT_DATA(creature->ambush_target);
    offset = self->bounding_radius * 0.5f;
    p = forward_of(self);
    tmp.x = p->x; tmp.y = p->y; tmp.z = p->z;
    a.x = a.x + offset * tmp.x;
    a.y = a.y + offset * tmp.y;
    a.z = a.z + offset * tmp.z;
    seen = 0;
    range = (float)(unsigned int)creature->field_194;
    if (distance < range) {
        if (!collision_line_hits_world(world_sections[WORLD_BASE].world, &a, &b))
            seen = !actor_segment_clear(self, &a, &b, 0, 0, 0);
    }
    if (seen || distance < point->sight_range) {
        if (creature->state != CREATURE_STATE_AMBUSH_BEHIND) {
            creature_attack_target(creature, controlled_actor);
        } else {
            float dot;

            dir.x = b.x - a.x; dir.y = b.y - a.y; dir.z = b.z - a.z;
            camera_vu0_normalize(&dir);
            p = forward_of(controlled_actor);
            dot = dir.x * p->x;
            p = forward_of(controlled_actor);
            dot = dot + dir.y * p->y;
            p = forward_of(controlled_actor);
            if (dpcmp(fptodp(dot + dir.z * p->z), 0.707) > 0)
                creature_attack_target(creature, controlled_actor);
        }
    }
    if (creature->state == CREATURE_STATE_AMBUSH_COVER) {
        if (ACTOR_FIELD(creature, float, 0x250) <= 0.0f) {
            RwV3d from;

            from.x = creature->move_target.x;
            from.y = a.y;
            from.z = creature->move_target.z;
            if (!collision_line_hits_world(world_sections[WORLD_BASE].world, &from, &b)
                && distance < (float)(unsigned int)creature->field_194
                && !(creature->flags2 & 0x100)) {
                creature->state = CREATURE_STATE_COVER_SHOOT;
                creature->boss_phase = 0;
            }
        }
    }
    if (creature->state == CREATURE_STATE_AMBUSH_COVER) {
        float dot;

        dir.x = b.x - a.x; dir.y = b.y - a.y; dir.z = b.z - a.z;
        camera_vu0_normalize(&dir);
        perp.x = -(creature->move_target.z - a.z);
        perp.y = 0.0f;
        perp.z = creature->move_target.x - a.x;
        camera_vu0_normalize(&perp);
        dot = dir.x * perp.x + dir.y * perp.y + dir.z * perp.z;
        if (dot < 0.0f) {
            perp.x = -perp.x;
            perp.y = -perp.y;
            perp.z = -perp.z;
        }
        tmp.x = a.x + perp.x;
        tmp.y = a.y + perp.y;
        tmp.z = a.z + perp.z;
        if (actor_turn_toward_point(self, &tmp, 0))
            actor_start_idle(self);
        return;
    }
    if (actor_turn_toward_point(self, &creature->move_target, 0))
        actor_start_idle(self);
}
