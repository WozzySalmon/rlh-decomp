/* actor_back_away_step 0x199808: byte for byte the original's (match_check.py: MATCH, 2026-11-20, the facing x and
 * the query's y are one variable, qy (found by a scan that merges a pinned variable into another of its type)).
 * The forced match's notes: the fuse pointer copy
 * written as an attach if/else per row (GCC cross-jumps the arms into one shared store block, so each arm loads
 * the row's x by its own base), the p1 components and the query sums in named float locals, the y+1.0 after the
 * query sums, and the row's x chain pinned to $f1.
 * When the actor is at least `distance` from the point (at its own height) it is done (the port's note: it
 * returns true then). Otherwise turns it toward the point (the call passes away = 0), raises its speed
 * ramp, and, for type 31 (inferred), looks along its facing for something behind it (a wall line test,
 * then an actor segment query): if the way is blocked its state (+0x270) becomes NPC_STATE_SCRIPT and it
 * returns 0; else it plays the backstep clip 43 (actor_play_and_back_step at the armour record's +0xc
 * speed) and returns 0. */
#include "npc.h"
#include "path.h"
#include "collision.h"
#include "camera_actor.h"

#define ARMOR_WORD_0C(a) (*(float *)((char *)ACTOR_ARMOR(a) + 0xc))   /* armour record +0xc: the backstep speed (open: the header leaves it unnamed) */

int actor_back_away_step(Actor *actor, RwV3d *point, float distance)
{
    RwV3d there;
    RwV3d *me;
    float height;
    RwV3d *p1;
    RwMatrix *m;
    RwV3d *f;
    RwV3d away;
    RwV3d fwd;
    RwV3d query;
    RwV3d half;
    RwV3d fwd2;
    float qx, qy, qz;   /* qy also holds the facing x first: one variable for both, as in the original (inferred) */
    float ax, ay, az;

    me = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    height = me->y;
    there.x = point->x;
    there.y = height;
    there.z = point->z;
    me = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    if (distance <= vec3_distance(me, &there))
        return 1;
    actor_turn_at_rate(actor, &there, 0, ACTOR_ARMOR(actor)->turn_rate * ACTOR_SPEED_RAMP(actor));
    actor_speed_scale_add(actor, point, -ARMOR_WORD_0C(actor));
    if (actor->type == 31) {
        p1 = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
        if (actor->attach) {
            m = path_point_position(actor->attach);
            qy = m->at.x;
            fwd.x = qy;
            f = &m->at;
            fwd.y = f->y;
            fwd.z = f->z;
        } else {
            qy = actor->forward.x;
            fwd.x = qy;
            f = &actor->forward;
            fwd.y = f->y;
            fwd.z = f->z;
        }
        ax = p1->x;
        ay = p1->y;
        az = p1->z;
        away.x = ax - fwd.x;
        away.y = ay - fwd.y;
        away.z = az - fwd.z;
        me = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
        if (collision_line_test(me, &away, &fwd, 0)) {
            ACTOR_STATE(actor) = NPC_STATE_SCRIPT;
            return 0;
        }
        p1 = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
        if (actor->attach) {
            m = path_point_position(actor->attach);
            qy = m->at.x;
            fwd2.x = qy;
            f = &m->at;
            fwd2.y = f->y;
            fwd2.z = f->z;
        } else {
            qy = actor->forward.x;
            fwd2.x = qy;
            f = &actor->forward;
            fwd2.y = f->y;
            fwd2.z = f->z;
        }
        half.x = fwd2.x * 0.5f;
        half.y = fwd2.y * 0.5f;
        half.z = fwd2.z * 0.5f;
        qx = p1->x + half.x;
        qy = p1->y + half.y + 1.0f;
        qz = p1->z + half.z;
        away.y = away.y + 1.0f;
        query.x = qx;
        query.y = qy;
        query.z = qz;
        if (actor_segment_query(actor, &query, &away, &away, 108, 2.0f)) {
            ACTOR_STATE(actor) = NPC_STATE_SCRIPT;
            return 0;
        }
    }
    actor_play_and_back_step(actor, ARMOR_WORD_0C(actor), 43);
    return 0;
}
