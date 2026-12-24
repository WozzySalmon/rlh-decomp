/* creature_ambush_wait 0x11a848: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since its frame is
 * scoped 16-byte vectors with inline helpers, and it is built as C++).
 * A creature lying in ambush (CREATURE_STATE_AMBUSH_COVER and CREATURE_STATE_AMBUSH_BEHIND; others turn to their
 * move target and idle). It sets the player as its target and asks for the centre point (message 126) of itself (A)
 * and of the target (B), moves A half the creature's radius along its heading and sees whether B is in sight: nearer
 * than the creature's sight range (field_194), no world wall between (collision_line_hits_world) and no actor
 * blocking (actor_segment_clear). Seen, or nearer than the ambush point's sight range, it attacks
 * (creature_attack_target) unless in CREATURE_STATE_AMBUSH_BEHIND, which attacks only when the player faces roughly
 * along the line (dot of the unit direction A to B with the player's forward above 0.707). In
 * CREATURE_STATE_AMBUSH_COVER with its timer (Creature.field_250) run out and no wall between its move target and B
 * within range and flags2 bit 0x100 clear, it rises to CREATURE_STATE_COVER_SHOOT (phase 0); otherwise it turns
 * towards the point one unit from A in the direction perpendicular to A's move target, on the side the player is on,
 * and idles when turned. */
#define BUILT_AS_CXX
#include "creature_update.h"
#include "collision.h"
#include "world.h"
#include "path.h"
#include "camera_actor.h"
#include "system.h"
#include "maths.h"

/* A vector as the original keeps one: 16 bytes, the last word unused (inferred: the frame's slots, the actor's fields). */
typedef struct { RwV3d v; float unused; } __attribute__((aligned(16))) PaddedVec;

/* The creature's data block at actor +0x168, only the words this function reads. */
typedef struct WaitData {
    char unknown_00[0x2c];
    unsigned int sight;          /* +0x2c (+0x194) how far it sees */
    char unknown_30[0xe8 - 0x30];
    float wait;                  /* +0xe8 (+0x250) seconds left to wait */
    Actor *ambush_target;        /* +0xec (+0x254) the ambush point */
    int phase;                   /* +0xf0 (+0x258) */
} WaitData;

static __inline__ void copy_vec3(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void set_vec3(RwV3d *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void sub_vec3(RwV3d *dst, RwV3d *a, RwV3d *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    dst->x = x;
    dst->y = y;
    dst->z = z;
}

static __inline__ void add_vec3(RwV3d *dst, RwV3d *a, RwV3d *b)
{
    float x = a->x + b->x;
    float y = a->y + b->y;
    float z = a->z + b->z;

    dst->x = x;
    dst->y = y;
    dst->z = z;
}

static __inline__ void neg_vec3(RwV3d *dst, RwV3d *src)
{
    float x = -src->x;
    float y = -src->y;
    float z = -src->z;

    dst->x = x;
    dst->y = y;
    dst->z = z;
}

static __inline__ void scale_vec3(RwV3d *dst, RwV3d *v, float k)
{
    dst->x = k * v->x;
    dst->y = k * v->y;
    dst->z = k * v->z;
}

/* v = -v, worked out in a vector of its own. */
static __inline__ void turn_back(RwV3d *v)
{
    RwV3d r;

    neg_vec3(&r, v);
    copy_vec3(v, &r);
}

/* o = a + b, worked out in a vector of its own. */
static __inline__ void set_add(RwV3d *o, RwV3d *a, RwV3d *b)
{
    RwV3d r;

    add_vec3(&r, a, b);
    copy_vec3(o, &r);
}

/* The actor's facing (its own row, or its attachment's), by value. */
static __inline__ PaddedVec facing_of(Actor *a)
{
    PaddedVec f;

    if (a->attach)
        copy_vec3(&f.v, &((RwMatrix *)path_point_position(a->attach))->at);
    else
        copy_vec3(&f.v, &a->forward);
    return f;
}

/* The distance between two points, each copied first. */
static __inline__ float point_distance(RwV3d *p, RwV3d *q)
{
    RwV3d a;
    RwV3d b;

    copy_vec3(&a, p);
    copy_vec3(&b, q);
    return vec3_distance_inline(&a, &b);
}

void creature_ambush_wait(Creature *creature)
{
    Actor *self = (Actor *)creature;
    WaitData *data = (WaitData *)ACTOR_DATA(creature);
    AmbushPointData *point;
    PaddedVec a;
    PaddedVec b;
    float distance;
    float offset;
    int seen;

    creature->target = controlled_actor;
    actor_send_message(self, self, MSG_AIM_POINT, (int)&a, 0);
    actor_send_message(creature->target, self, MSG_AIM_POINT, (int)&b, 0);
    distance = point_distance(&a.v, &b.v);
    point = AMBUSH_POINT_DATA(data->ambush_target);
    offset = self->bounding_radius * 0.5f;
    {
        PaddedVec d;
        PaddedVec f;

        if (self->attach)
            copy_vec3(&f.v, &((RwMatrix *)path_point_position(self->attach))->at);
        else
            copy_vec3(&f.v, &self->forward);
        scale_vec3(&d.v, &f.v, offset);
        add_vec3(&a.v, &a.v, &d.v);
    }
    seen = 0;
    if (distance < (float)data->sight) {
        if (!collision_line_hits_world(world_sections[WORLD_BASE].world, &a.v, &b.v))
            seen = !actor_segment_clear(self, &a.v, &b.v, 0, 0, 0);
    }
    if (seen || distance < point->sight_range) {
        if (creature->state != CREATURE_STATE_AMBUSH_BEHIND) {
            creature_attack_target(creature, controlled_actor);
        } else {
            PaddedVec dir;

            sub_vec3(&dir.v, &b.v, &a.v);
            vec3_normalize_inline(&dir.v);
            {
                PaddedVec fx;
                PaddedVec fy;
                PaddedVec fz;
                float dot;

                if (controlled_actor->attach)
                    copy_vec3(&fx.v, &((RwMatrix *)path_point_position(controlled_actor->attach))->at);
                else
                    copy_vec3(&fx.v, &controlled_actor->forward);
                dot = dir.v.x * fx.v.x;
                if (controlled_actor->attach)
                    copy_vec3(&fy.v, &((RwMatrix *)path_point_position(controlled_actor->attach))->at);
                else
                    copy_vec3(&fy.v, &controlled_actor->forward);
                dot += dir.v.y * fy.v.y;
                if (controlled_actor->attach)
                    copy_vec3(&fz.v, &((RwMatrix *)path_point_position(controlled_actor->attach))->at);
                else
                    copy_vec3(&fz.v, &controlled_actor->forward);
                dot += dir.v.z * fz.v.z;
                if ((double)dot > 0.707)
                    creature_attack_target(creature, controlled_actor);
            }
        }
    }
    if (creature->state == CREATURE_STATE_AMBUSH_COVER) {
        if (data->wait <= 0.0f) {
            PaddedVec from;

            copy_vec3(&from.v, &creature->move_target);
            from.v.y = a.v.y;
            if (!collision_line_hits_world(world_sections[WORLD_BASE].world, &from.v, &b.v)
                && distance < (float)data->sight && !(creature->flags2 & 0x100)) {
                creature->state = CREATURE_STATE_COVER_SHOOT;
                data->phase = 0;
            }
        }
    }
    if (creature->state == CREATURE_STATE_AMBUSH_COVER) {
        PaddedVec dir;

        sub_vec3(&dir.v, &b.v, &a.v);
        vec3_normalize_inline(&dir.v);
        {
            PaddedVec line;
            PaddedVec side;
            PaddedVec spot;

            sub_vec3(&line.v, &creature->move_target, &a.v);
            set_vec3(&side.v, -line.v.z, 0.0f, line.v.x);
            vec3_normalize_inline(&side.v);
            if (dir.v.x * side.v.x + dir.v.y * side.v.y + dir.v.z * side.v.z < 0.0f)
                turn_back(&side.v);
            set_add(&spot.v, &a.v, &side.v);
            if (actor_turn_toward_point(self, &spot.v, 0))
                actor_start_idle(self);
        }
    } else if (actor_turn_toward_point(self, &creature->move_target, 0)) {
        actor_start_idle(self);
    }
}
