/* actor_back_away_step 0x199808: UNCHECKED (match_check.py: NO MATCH, 110 words differ, ours 162 words, original
 * 172; the original reloads the copied facing vector from the stack for the subtraction and the halving and hoists
 * one load into each arm of the attach ternary (a branch-likely with the load in its delay slot), where ours
 * forwards the copied values in registers; the type-31 block is the same statement for statement but laid out
 * differently).
 * * its own height). Otherwise turns it toward the point (the call passes away = 0), raises its speed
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
    RwV3d *f;
    RwV3d away;
    RwV3d fwd;
    RwV3d query;
    RwV3d half;
    RwV3d fwd2;

    me = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    height = me->y;
    there.x = point->x;
    there.y = height;
    there.z = point->z;
    me = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    if (distance <= vec3_distance(me, &there))
        return 1;
    actor_turn_at_rate(actor, &there, 0, ACTOR_ARMOR(actor)->field_10 * ACTOR_SPEED_RAMP(actor));
    actor_speed_scale_add(actor, point, -ARMOR_WORD_0C(actor));
    if (actor->type == 31) {
        p1 = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
        f = actor->attach ? (RwV3d *)((char *)path_point_position(actor->attach) + 0x20) : &actor->forward;
        fwd.x = f->x;
        fwd.y = f->y;
        fwd.z = f->z;
        away.x = p1->x - fwd.x;
        away.y = p1->y - fwd.y;
        away.z = p1->z - fwd.z;
        me = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
        if (collision_line_test(me, &away, &fwd, 0)) {
            ACTOR_STATE(actor) = NPC_STATE_SCRIPT;
            return 0;
        }
        p1 = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
        f = actor->attach ? (RwV3d *)((char *)path_point_position(actor->attach) + 0x20) : &actor->forward;
        fwd2.x = f->x;
        fwd2.y = f->y;
        fwd2.z = f->z;
        half.x = fwd2.x * 0.5f;
        half.y = fwd2.y * 0.5f;
        half.z = fwd2.z * 0.5f;
        away.y = away.y + 1.0f;
        query.x = p1->x + half.x;
        query.y = p1->y + half.y + 1.0f;
        query.z = p1->z + half.z;
        if (actor_segment_query(2.0f, actor, &query, &away, &away, 108)) {
            ACTOR_STATE(actor) = NPC_STATE_SCRIPT;
            return 0;
        }
    }
    actor_play_and_back_step(actor, 43, ARMOR_WORD_0C(actor));
    return 0;
}
