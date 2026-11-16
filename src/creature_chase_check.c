/* creature_chase_check 0x117c88: per-update check of a chasing creature.
 * Drops an invalid target (CREATURE_STATE_IDLE). A player-type (kind 6) target without
 * a weapon in clear sight is attacked at once (returns 1). A creature whose
 * AI flags are negative and flags2 has 0x100000 counts the time without
 * sight; after 3 s it goes to the search state CREATURE_STATE_TURN_TO_POINT,
 * otherwise in states
 * CREATURE_STATE_ATTACK / CREATURE_STATE_MELEE it sidesteps along its right
 * axis. With sight and a clear
 * line it returns 1; else it gives up or follows the route (returns 0). */
#include "creature.h"
#include "actor_kind.h"
#include "collision.h"
#include "cone.h"
#include "world.h"
#include "gameplay.h"
#include "system.h"


int creature_chase_check(Creature *creature)
{
    Actor *self = (Actor *)creature;
    Actor *target = creature->target;
    AiInfo *info = ((AiRecord *)creature->link)->info;
    RwV3d *pa, *fwd, from, d, end;
    float scale;
    int ok, flags, ai;

    if (!creature_target_valid(creature, target)) {
        creature->state = CREATURE_STATE_IDLE;
        creature->flags2 &= ~0x20000000u;
        creature->target = 0;
        return 0;
    }
    if (target->kind == KIND_NPC && creature->type != 25 && ACTOR_FIELD(target, int, 0x1dc) == 0) {
        if (line_of_sight(self, controlled_actor, 1, 0)) {
            creature_attack_target(creature, controlled_actor);
            return 1;
        }
    }
    flags = info->flags;
    if (flags < 0 && (creature->flags2 & 0x100000)) {
        creature->lost_sight_timer += 0.033333335f;
        if (3.0f < creature->lost_sight_timer) {
            actor_start_idle(self);
            creature->state = CREATURE_STATE_TURN_TO_POINT;
            pa = self->attach ? actor_target_position(self->attach) : &self->pos;
            fwd = self->attach ? (RwV3d *)((char *)path_point_position(self->attach) + 0x20) : &self->forward;
            creature->move_target.x = pa->x - fwd->x;
            creature->target = 0;
            creature->move_target.y = pa->y - fwd->y;
            creature->flags2 &= ~0x20000000u;
            creature->move_target.z = pa->z - fwd->z;
            creature->lost_sight_timer = 0.0f;
            return 0;
        }
        if (creature->state == CREATURE_STATE_ATTACK || creature->state == CREATURE_STATE_MELEE) {
            pa = self->attach ? actor_target_position(self->attach) : &self->pos;
            from = *pa;
            if (self->attach) {
                RwV3d *row = path_point_position(self->attach);
                d.x = -row->x;
                d.y = -row->y;
                d.z = -row->z;
            } else {
                d.x = -creature->back_axis.x;
                d.y = -creature->back_axis.y;
                d.z = -creature->back_axis.z;
            }
            d.x = d.x + d.x;
            d.y = d.y + d.y;
            d.z = d.z + d.z;
            end.x = from.x + d.x;
            end.y = from.y + d.y;
            end.z = from.z + d.z;
            if (collision_line_hits_world(world_sections[WORLD_BASE].world, &from, &end)) {
                end.x = from.x - d.x;
                end.y = from.y - d.y;
                end.z = from.z - d.z;
                if (collision_line_hits_world(world_sections[WORLD_BASE].world, &from, &end))
                    goto sight;
                scale = -0.1f;
            } else
                scale = 0.1f;
            self->velocity.x = d.x * scale;
            self->velocity.y = d.y * scale;
            creature->flags2 |= 0x800000;
            self->velocity.z = d.z * scale;
        }
    } else if (!(creature->flags2 & 0x20000) && creature->lost_sight_timer > 0.0f) {
        creature->lost_sight_timer -= 0.033333335f;
    }
sight:
    ok = 1;
    if (creature->type != 31 && (creature->ai_flags & 0x11)) {
        RwV3d a, b;

        pa = self->attach ? actor_target_position(self->attach) : &self->pos;
        a = *pa;
        pa = target->attach ? actor_target_position(target->attach) : &target->pos;
        b = *pa;
        a.y = dptofp(dpadd(fptodp(a.y), 0.5));
        b.y = dptofp(dpadd(fptodp(b.y), 0.5));
        ok = collision_line_clear(&a, &b);
    }
    if (line_of_sight(self, target, 1, 0) && ok)
        return 1;
    creature->flags2 &= ~0x20000000u;
    flags = info->flags;
    if (flags < 0 && (flags & 0x1f)) {
        ai = creature->ai_flags;
        if (ai & 1) {
            creature->ai_flags = (ai | 0x10) & ~1u;
            return 0;
        }
        if ((ai & 0x10) && actor_follow_route_to_actor(self, target))
            return 0;
        creature->ai_flags = 0;
    } else {
        actor_start_idle(self);
        creature->target = 0;
    }
    creature->state = CREATURE_STATE_IDLE;
    return 0;
}
