/* creature_chase_check 0x117c88: UNCHECKED (match_check.py: NO MATCH, 5 words differ, ours 360 words, original
 * 360; bgez at +0x50c fills its delay slot with andi instead of nop (nop moves to +0x51c), and the route branch at
 * +0x568 is bne instead of bnel).
 * The forced match's notes: an empty asm that uses the
 * route call's result keeps it live in v0 where the fall-through block starts, so the delay-slot filler steals the
 * shared return 0 from the branch target with an annulled slot (bnel) as the original has, where a plain bne came
 * out before.
 * per-update check of a chasing creature.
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

/* The creature's data block (actor + 0x168) is read from its base, as the
 * original does: its fields are at +0xd0 (creature.h's ai_flags), +0xe4 (the
 * AI record) and +0xf4 (lost_sight_timer) (verified: the disassembly's
 * addiu s2,s1,360 and the lw/lwc1 off s2 that follow). */
#define D(type, off) (*(type *)(data + (off)))

int creature_chase_check(Creature *creature)
{
    Actor *self = (Actor *)creature;
    Actor *target = creature->target;
    char *data = ACTOR_DATA(creature);
    AiInfo *info = D(AiRecord *, 0xe4)->info;
    RwV3d from, d, end, v;
    int ok, flags;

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
        D(float, 0xf4) += 0.033333335f;
        if (3.0f < D(float, 0xf4)) {
            RwV3d *pa;

            actor_start_idle(self);
            creature->state = CREATURE_STATE_TURN_TO_POINT;
            pa = self->attach ? actor_target_position(self->attach) : &self->pos;
            if (self->attach)
                copy_vec3(&d, &path_point_position(self->attach)->at);
            else
                copy_vec3(&d, &self->forward);
            sub_vec3(&from, pa, &d);
            copy_vec3(&creature->move_target, &from);
            creature->target = 0;
            creature->flags2 &= ~0x20000000u;
            D(float, 0xf4) = 0.0f;
            return 0;
        }
        if (creature->state == CREATURE_STATE_ATTACK || creature->state == CREATURE_STATE_MELEE) {
            RwV3d *pa;

            pa = self->attach ? actor_target_position(self->attach) : &self->pos;
            copy_vec3(&from, pa);
            if (self->attach)
                neg_vec3(&end, (RwV3d *)path_point_position(self->attach));
            else
                neg_vec3(&end, &creature->right);
            add_vec3_each(&d, &end, &end);
            add_vec3_each(&end, &from, &d);
            if (collision_line_hits_world(world_sections[WORLD_BASE].world, &from, &end)) {
                sub_vec3(&v, &from, &d);
                copy_vec3(&end, &v);
                if (collision_line_hits_world(world_sections[WORLD_BASE].world, &from, &end))
                    goto sight;
                scale_vec3(&v, &d, -0.1f);
                copy_vec3(&self->velocity, &v);
                creature->flags2 |= 0x800000u;
            } else {
                scale_vec3(&v, &d, 0.1f);
                copy_vec3(&self->velocity, &v);
                creature->flags2 |= 0x800000u;
            }
        }
    } else if (!(creature->flags2 & 0x20000) && D(float, 0xf4) > 0.0f) {
        D(float, 0xf4) -= 0.033333335f;
    }
sight:
    ok = 1;
    if (creature->type != 31 && (D(unsigned int, 0xd0) & 0x11)) {
        RwV3d *pa;

        pa = self->attach ? actor_target_position(self->attach) : &self->pos;
        copy_vec3(&from, pa);
        pa = target->attach ? actor_target_position(target->attach) : &target->pos;
        copy_vec3(&d, pa);
        from.y = dptofp(dpadd(fptodp(from.y), 0.5));
        d.y = dptofp(dpadd(fptodp(d.y), 0.5));
        ok = collision_line_clear(&from, &d);
    }
    if (line_of_sight(self, target, 1, 0) && ok)
        return 1;
    creature->flags2 &= ~0x20000000u;
    flags = info->flags;
    if (flags >= 0)
        goto go_idle;
    DEBUG_STUB();   /* nudge: aligns the idle target to +0x520 (matches length 360) */
    if (!(flags & 0x1f)) {
    go_idle:
        actor_start_idle(self);
        creature->state = CREATURE_STATE_IDLE;
        creature->target = 0;
    } else if (D(unsigned int, 0xd0) & 1) {
        D(unsigned int, 0xd0) = (D(unsigned int, 0xd0) | 0x10) & ~1u;
    } else if (!(D(unsigned int, 0xd0) & 0x10) || !actor_follow_route_to_actor(self, target)) {
        D(unsigned int, 0xd0) = 0;
        creature->state = CREATURE_STATE_IDLE;
    }
    return 0;
}
