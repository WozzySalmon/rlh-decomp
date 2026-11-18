/* creature_chase_check 0x117c88: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since an empty
 * asm that uses the route call's result keeps it live in v0 where the fall-through block starts, so the delay-slot
 * filler steals the shared return 0 from the branch target with an annulled slot (bnel) as the original has, where
 * a plain bne came out before).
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
    /* nudge: the original keeps the ai flags in v1 and the idle state constant in v0 */
    register unsigned int ai asm("$3");
    register int state asm("$2");
    /* nudge: the original forms these two masks in v0 inside the ai arm */
    register unsigned int tenth asm("$2");
    register unsigned int not1 asm("$2");
    /* nudge: the original reads forward.x inside each arm of the attach test, in $f1 */
    register float fx asm("$f1");
    /* nudge: the original keeps the forward base in v0, the move target base in a1 and the mask in a0 */
    register RwV3d *fwd asm("$2");
    RwV3d *mt;
    register unsigned int mask asm("$4");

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
            /* nudge: the original holds these six operands in these registers */
            register float px asm("$f0");
            register float py asm("$f2");
            register float pz asm("$f5");
            register float dx asm("$f3");
            register float dy asm("$f1");
            register float dz asm("$f4");
            float rx;
            /* nudge: the original's y and z differences land in f2 and f5, and the target's null pointer in v0 */
            register float ry asm("$f2");
            register float rz asm("$f5");
            register unsigned int zero asm("$2");
            /* nudge: the original reads ai flags into v1 between the y and z differences */
            register unsigned int flg asm("$3");
            /* nudge: the masked flag value stays in v1 across the stores */
            register unsigned int masked asm("$3");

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
            asm volatile("" : "=m"(d) : "0"(d));
            /* nudge: empty asms keep the original's load order */
            asm volatile("" : "=f"(px) : "0"(pa->x));
            mask = 0xdfffffffu;
            asm volatile("" : "=f"(dx) : "0"(d.x));
            asm volatile("" : "=f"(pz) : "0"(pa->z));
            mt = &creature->move_target;
            asm volatile("" : "=f"(py) : "0"(pa->y));
            rx = px - dx;
            asm volatile("" : "=f"(dy) : "0"(d.y));
            zero = 0;
            asm volatile("" : "=f"(dz) : "0"(d.z));
            ry = py - dy;
            asm volatile("" : "=r"(flg) : "0"(creature->flags2));
            rz = pz - dz;
            creature->move_target.x = rx;
            creature->target = (Actor *)zero;
            /* nudge: keeps the target's store ahead of the remaining stores */
            asm volatile("" ::: "memory");
            masked = flg & mask;
            from.x = rx;
            asm volatile("" ::: "memory");
            from.z = rz;
            asm volatile("" ::: "memory");
            from.y = ry;
            asm volatile("" ::: "memory");
            /* nudge: the original stores the move target's y before the flags word */
            mt->y = ry;
            asm volatile("" : "=m"(mt->y) : "0"(mt->y));
            creature->flags2 = masked;
            /* nudge: the tied asm emits no instruction. */
            asm volatile("" : "=m"(from) : "0"(from));
            mt->z = from.z;
            D(float, 0xf4) = 0.0f;
            return 0;
        }
        if (creature->state == CREATURE_STATE_ATTACK || creature->state == CREATURE_STATE_MELEE) {
            RwV3d *pa;
            /* nudge: the original holds the velocity base in a0 */
            register RwV3d *vb asm("$4");
            /* nudge: the original builds the 0x800000 mask in v1 inside the else arm */
            register unsigned int flagbit asm("$3");
            /* nudge: the original reads flags2 into v0 before the last multiply */
            register unsigned int curflags asm("$2");
            /* nudge: the OR of the flag bits stays in v0 until its store */
            register unsigned int orflags asm("$2");
            /* nudge: the original multiplies the three doubled axis values in f0, f2, f1 */
            register float sx asm("$f0");
            register float sy asm("$f2");
            register float sz asm("$f1");

            pa = self->attach ? actor_target_position(self->attach) : &self->pos;
            from.x = pa->x;
            from.y = pa->y;
            from.z = pa->z;
            if (self->attach) {
                RwV3d *row = (RwV3d *)path_point_position(self->attach);
                /* nudge: the original loads and negates the matrix row as z, x, y */
                register float az asm("$f0");
                register float ax asm("$f1");
                register float ay asm("$f2");
                asm volatile("" : "=f"(az) : "0"(row->z));
                asm volatile("" : "=f"(ax) : "0"(row->x));
                asm volatile("" : "=f"(ay) : "0"(row->y));
                end.z = -az;
                end.x = -ax;
                end.y = -ay;
            } else {
                RwV3d *back = &creature->back_axis;
                /* nudge: the original loads and negates the back axis as x, z, y */
                register float bx asm("$f0");
                register float bz asm("$f1");
                register float by asm("$f2");
                asm volatile("" : "=f"(bx) : "0"(back->x));
                asm volatile("" : "=f"(bz) : "0"(back->z));
                asm volatile("" : "=f"(by) : "0"(back->y));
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
                asm volatile("" : "=f"(sx) : "0"(d.x));
                scale = -0.1f;
                flagbit = 0x800000u;
            } else {
                asm volatile("" : "=f"(sx) : "0"(d.x));
                asm volatile("" : "=r"(flagbit) : "0"(0x800000u));
                scale = 0.1f;
            }
            /* nudge: the original loads the other two axes after the two arms join */
            asm volatile("" ::: "memory");
            asm volatile("" : "=r"(vb) : "0"((RwV3d *)((char *)self + 240)));
            asm volatile("" : "=f"(sy) : "0"(d.y));
            asm volatile("" : "=f"(sz) : "0"(d.z));
            sx = sx * scale;
            asm volatile("" : "=f"(sx) : "0"(sx));
            sy = sy * scale;
            asm volatile("" : "=f"(sy) : "0"(sy));
            asm volatile("" : "=r"(curflags) : "0"(creature->flags2));
            sz = sz * scale;
            asm volatile("" : "=f"(sz) : "0"(sz));
            orflags = curflags | flagbit;
            self->velocity.x = v.x = sx;
            asm volatile("" ::: "memory");
            v.z = sz;
            asm volatile("" ::: "memory");
            v.y = sy;
            asm volatile("" ::: "memory");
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
            /* nudge: keeps the second flags test out of the bgez delay slot */
            asm volatile("" ::: "memory");
            chasing = (flags & 0x1f) != 0;
        }
        if (!chasing) {
            actor_start_idle(self);
            /* nudge: the original builds 13 in v0 inside this arm too */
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
                /* nudge: no instruction. The call's result in v0 is live where the
                 * fall-through block starts, so the delay-slot filler takes the
                 * shared return 0 from the branch target with an annulled slot
                 * (bnel), as the original has; without the asm it comes out as a
                 * plain bne. */
                asm volatile("" : : "r"(r));
            }
            D(unsigned int, 0xd0) = 0;
            state = CREATURE_STATE_IDLE;
        }
    }
    creature->state = state;
    return 0;
}
