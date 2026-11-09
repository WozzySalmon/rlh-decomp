/* actor_back_away_step 0x199808: UNCHECKED (match_check.py: NO MATCH, 116 words differ, ours 161 words, original 172; the original calls actor_speed_scale_add with the point in a1 (the header's prototype has two parameters), reloads the copied facing vector from the stack where ours forwards it, and the rest of the structure is close but not identical). When the actor is at least `distance` from the point (at
 * its own height). Otherwise turns it toward the point (the call passes away = 0), raises its speed ramp, and, for
 * type 31 (inferred), looks along its facing for something behind it (a wall line test, then an actor segment query):
 * if the way is blocked its state (+0x270) becomes 13 and it returns 0; else it plays the backstep clip 43
 * (actor_play_and_back_step at the armour record's +0xc speed) and returns 0. */
#include "npc.h"
#include "path.h"
#include "collision.h"
#include "camera_actor.h"

#define ARMOR_WORD_0C(a) (*(float *)((char *)ACTOR_ARMOR(a) + 0xc))   /* armour record +0xc: the backstep speed (open: the header leaves it unnamed) */

static __inline__ void vec_copy(RwV3d *out, RwV3d *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void vec_sub(RwV3d *out, RwV3d *a, RwV3d *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

int actor_back_away_step(Actor *actor, RwV3d *point, float distance)
{
    RwV3d there;
    RwV3d *me;
    RwV3d *p1;
    RwV3d *f;
    RwV3d away;
    RwV3d fwd;
    RwV3d query;
    RwV3d half;
    RwV3d fwd2;

    me = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    there.x = point->x;
    there.y = me->y;
    there.z = point->z;
    me = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    if (distance <= vec3_distance(me, &there))
        return 1;
    actor_turn_at_rate(actor, &there, 0, ACTOR_ARMOR(actor)->field_10 * ACTOR_SPEED_RAMP(actor));
    actor_speed_scale_add(actor, point, -ARMOR_WORD_0C(actor));
    if (actor->type == 31) {
        p1 = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
        f = actor->attach ? (RwV3d *)((char *)path_point_position(actor->attach) + 0x20) : &actor->forward;
        vec_copy(&fwd, f);
        vec_sub(&away, p1, &fwd);
        me = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
        if (collision_line_test(me, &away, &fwd, 0)) {
            ACTOR_STATE(actor) = 13;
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
            ACTOR_STATE(actor) = 13;
            return 0;
        }
    }
    actor_play_and_back_step(actor, 43, ARMOR_WORD_0C(actor));
    return 0;
}
