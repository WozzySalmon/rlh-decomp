/* creature_chase_check 0x117c88: UNCHECKED (match_check.py: NO MATCH, 278 words differ, ours 355 words, original
 * 360; without the pins the ai flags and the state leave v1 and v0, and one return-0 branch is a plain bne where
 * the original's is a branch-likely (5 words shorter); 2026-11-20: was a forced match, its 31 register pins and 36
 * empty asms dropped by the owner's rule of 2026-11-19). The forced match's notes: an empty asm that uses the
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
 * link) and +0xf4 (lost_sight_timer) (verified: the disassembly's
 * addiu s2,s1,360 and the lw/lwc1 off s2 that follow). */
#define D(type, off) (*(type *)(data + (off)))

int creature_chase_check(Creature *creature)
{
    Actor *self = (Actor *)creature;
    Actor *target = creature->target;
    char *data = ACTOR_DATA(creature);
    AiInfo *info = ((AiRecord *)D(CreatureLink *, 0xe4))->info;
    RwV3d from, d, end, v;
    float scale;
    int ok, flags;
    unsigned int ai;
    int state;
    unsigned int tenth;
    unsigned int not1;
    float fx;
    RwV3d *fwd;
    RwV3d *mt;
    unsigned int mask;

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
            float px;
            float py;
            float pz;
            float dx;
            float dy;
            float dz;
            float rx;
            float ry;
            float rz;
            unsigned int zero;
            unsigned int flg;
            unsigned int masked;

            actor_start_idle(self);
            creature->state = CREATURE_STATE_TURN_TO_POINT;
            pa = self->attach ? actor_target_position(self->attach) : &self->pos;
            if (self->attach) {
                fwd = &path_point_position(self->attach)->at;
                fx = fwd->x;
            } else {
                fwd = &self->forward;
                fx = fwd->x;
            }
            d.x = fx;
            d.y = fwd->y;
            d.z = fwd->z;
            /* nudge: the tied asm emits no instruction; the original re-reads all three copies of the
             * forward vector from the stack. */
            px = pa->x;
            mask = 0xdfffffffu;
            dx = d.x;
            pz = pa->z;
            mt = &creature->move_target;
            py = pa->y;
            rx = px - dx;
            dy = d.y;
            zero = 0;
            dz = d.z;
            ry = py - dy;
            flg = creature->flags2;
            rz = pz - dz;
            creature->move_target.x = rx;
            creature->target = (Actor *)zero;
            masked = flg & mask;
            from.x = rx;
            from.z = rz;
            from.y = ry;
            mt->y = ry;
            creature->flags2 = masked;
            mt->z = from.z;
            D(float, 0xf4) = 0.0f;
            return 0;
        }
        if (creature->state == CREATURE_STATE_ATTACK || creature->state == CREATURE_STATE_MELEE) {
            RwV3d *pa;
            RwV3d *vb;
            unsigned int flagbit;
            unsigned int curflags;
            unsigned int orflags;
            float sx;
            float sy;
            float sz;

            pa = self->attach ? actor_target_position(self->attach) : &self->pos;
            from.x = pa->x;
            from.y = pa->y;
            from.z = pa->z;
            if (self->attach) {
                RwV3d *row = (RwV3d *)path_point_position(self->attach);
                float az;
                float ax;
                float ay;
                az = row->z;
                ax = row->x;
                ay = row->y;
                end.z = -az;
                end.x = -ax;
                end.y = -ay;
            } else {
                RwV3d *back = &creature->back_axis;
                float bx;
                float bz;
                float by;
                bx = back->x;
                bz = back->z;
                by = back->y;
                end.x = -bx;
                end.z = -bz;
                end.y = -by;
            }
            d.x = end.x + end.x;
            d.y = end.y + end.y;
            d.z = end.z + end.z;
            end.x = from.x + d.x;
            end.y = from.y + d.y;
            end.z = from.z + d.z;
            if (collision_line_hits_world(world_sections[WORLD_BASE].world, &from, &end)) {
                v.x = from.x - d.x;
                v.y = from.y - d.y;
                v.z = from.z - d.z;
                end.x = v.x;
                end.y = v.y;
                end.z = v.z;
                if (collision_line_hits_world(world_sections[WORLD_BASE].world, &from, &end))
                    goto sight;
                sx = d.x;
                scale = -0.1f;
                flagbit = 0x800000u;
            } else {
                sx = d.x;
                flagbit = 0x800000u;
                scale = 0.1f;
            }
            vb = (RwV3d *)((char *)self + 240);
            sy = d.y;
            sz = d.z;
            sx = sx * scale;
            sy = sy * scale;
            curflags = creature->flags2;
            sz = sz * scale;
            orflags = curflags | flagbit;
            self->velocity.x = v.x = sx;
            v.z = sz;
            v.y = sy;
            vb->y = sy;
            creature->flags2 = orflags;
            vb->z = v.z;
        }
    } else if (!(creature->flags2 & 0x20000) && D(float, 0xf4) > 0.0f) {
        D(float, 0xf4) -= 0.033333335f;
    }
sight:
    ok = 1;
    if (creature->type != 31 && (D(unsigned int, 0xd0) & 0x11)) {
        RwV3d *pa;

        pa = self->attach ? actor_target_position(self->attach) : &self->pos;
        from.x = pa->x;
        from.y = pa->y;
        from.z = pa->z;
        pa = target->attach ? actor_target_position(target->attach) : &target->pos;
        d.x = pa->x;
        d.y = pa->y;
        d.z = pa->z;
        from.y = dptofp(dpadd(fptodp(from.y), 0.5));
        d.y = dptofp(dpadd(fptodp(d.y), 0.5));
        ok = collision_line_clear(&from, &d);
    }
    if (line_of_sight(self, target, 1, 0) && ok)
        return 1;
    creature->flags2 &= ~0x20000000u;
    flags = info->flags;
    {
        int chasing = flags < 0;
        if (chasing) {
            chasing = (flags & 0x1f) != 0;
        }
        if (!chasing) {
            actor_start_idle(self);
            state = CREATURE_STATE_IDLE;
            creature->target = 0;
        } else {
            ai = D(unsigned int, 0xd0);
            if (ai & 1) {
                not1 = 0xfffffffeu;
                D(unsigned int, 0xd0) = (ai | 0x10) & not1;
                return 0;
            }
            tenth = ai & 0x10;
            if (tenth) {
                int r = actor_follow_route_to_actor(self, target);
                if (r)
                    return 0;
            }
            D(unsigned int, 0xd0) = 0;
            state = CREATURE_STATE_IDLE;
        }
    }
    creature->state = state;
    return 0;
}
