/* ammo_update 0x14ddb0: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since its frame is scoped
 * 16-byte vectors with inline helpers, and what the projectile hangs on and its owner go through one variable, and
 * it is built as C++).
 * One update of a projectile. Runs the first-update set-up while the actor is hidden (flags & 2), feeds its particle
 * or smoke trail (types 119, 127, 129 and the effect of flag 0x8000), moves it straight or ballistically, drives its
 * beam, counts its life down, steers the scope camera, and when the life is spent (or flag 0x40000000) detonates,
 * deletes it and plays its impact sound (verified from the disassembly; roles of the tests inferred). */
#define BUILT_AS_CXX
#include "ammo.h"
#include "actor_kind.h"
#include "attach.h"
#include "camera.h"
#include "gameplay.h"
#include "light.h"
#include "effect.h"
#include "fx.h"
#include "player.h"
#include "system.h"
#include "weapon.h"
#include "renderware.h"
#include "maths.h"


#define POSITION(a) ((a)->attach ? actor_target_position((a)->attach) : &(a)->pos)

/* A vector as the original keeps one: 16 bytes, the last word unused (inferred: the frame's slots, the actor's fields). */
typedef struct { RwV3d v; float unused; } __attribute__((aligned(16))) PaddedVec;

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

static __inline__ void add_vec3(RwV3d *dst, RwV3d *a, RwV3d *b)
{
    float x = a->x + b->x;
    float y = a->y + b->y;
    float z = a->z + b->z;

    dst->x = x;
    dst->y = y;
    dst->z = z;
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

static __inline__ void scale_vec3(RwV3d *dst, RwV3d *v, float k)
{
    dst->x = k * v->x;
    dst->y = k * v->y;
    dst->z = k * v->z;
}

/* o = the forward axis of the actor's matrix, or of what it is attached to. */
static __inline__ void actor_forward(RwV3d *o, Actor *a)
{
    if (a->attach)
        copy_vec3(o, &((RwMatrix *)path_point_position(a->attach))->at);
    else
        copy_vec3(o, &a->forward);
}

static __inline__ void point_behind(RwV3d *o, RwV3d *from, Actor *a, float distance)
{
    PaddedVec step;
    PaddedVec forward;

    actor_forward(&forward.v, a);
    scale_vec3(&step.v, &forward.v, distance);
    sub_vec3(o, from, &step.v);
}

static __inline__ void point_ahead(RwV3d *o, RwV3d *from, Actor *a, float distance)
{
    PaddedVec step;
    PaddedVec forward;

    actor_forward(&forward.v, a);
    scale_vec3(&step.v, &forward.v, distance);
    add_vec3(o, from, &step.v);
}

void ammo_update(Actor *a)
{
    AmmoRecord *r = &((Ammo *)a)->r;

    if (a->flags & 2)
        weapon_projectile_first_update(a);
    if (r->flags & 0x8000) {
        int handle = r->trail;
        PaddedVec at;
        RwMatrix m;

        copy_vec3(&at.v, POSITION(a));
        frame_set_matrix((RwMatrix *)(a->attach ? path_point_position(a->attach) : (void *)&a->right), &m);
        m.pos = at.v;
        RwMatrixUpdate(&m);
        effect_set_matrix(handle, &m);
    } else if (r->type == 119 && r->trail >= 0) {
        PaddedVec velocity;
        PaddedVec pull;

        set_vec3(&velocity.v, r->velocity.x, r->velocity.y, r->velocity.z);
        set_vec3(&pull.v, 0.0f, 0.0f, 0.0f);
        particle_set_colour_range(ammo_colour_type119_a, ammo_colour_type119_b);
        particle_trail_emit(r->trail, POSITION(a), &velocity.v, &pull.v, 10, 0.1666666716337204f, 0.25f, -1.0f);
    } else if (r->type == 129 && r->trail >= 0) {
        if (AMMO_ACTOR_0X270(a) < 2)
            smoke_trail_emit(r->trail, POSITION(a), 5, 0.5f, 0.125f, -0.125f);
        else
            smoke_trail_emit(r->trail, POSITION(a), 5, 1.0f, 0.125f, 1.0f);
    } else if (r->flags & 1) {
        PaddedVec velocity;
        float speed;
        int from_creature;

        set_vec3(&velocity.v, r->velocity.x, r->velocity.y, r->velocity.z);
        speed = vec3_length_inline(&velocity.v);
        if (r->trail >= 0) {
            PaddedVec pull;

            set_vec3(&pull.v, 0.0f, -9.800000190734863f, 0.0f);
            if (r->type == 127) {
                particle_set_colour_range(ammo_colour_type127_a, ammo_colour_type127_b);
                particle_trail_emit(r->trail, POSITION(a), &velocity.v, &pull.v, 10, 0.1666666716337204f, 0.25f, -1.0f);
            } else {
                particle_set_colour_range(ammo_colour_default_a, ammo_colour_default_b);
                particle_trail_emit(r->trail, POSITION(a), &velocity.v, &pull.v, 10, 1.0f, 0.10000000149011612f, 0.20000000298023224f);
            }
        }
        from_creature = a->owner ? a->owner->kind == KIND_CREATURE : 0;
        if (!(r->flags & 0x80)) {
            int spent = 0;
            PaddedVec at;

            copy_vec3(&at.v, POSITION(a));
            if (weapon_any_actor_near(&at.v, from_creature, r->blast_inner * 0.5f))
                spent = 1;
            else if (speed < 1.0f)
                spent = 1;
            if (spent)
                r->life_frames = 0;
        }
    }
    if (!(a->flags & 2) && !(r->flags & 2)) {
        if (r->flags & 1)
            ammo_move_ballistic(a);
        else
            ammo_move_straight(a);
        if (r->beam) {
            float length = r->beam_length < AMMO_DISTANCE_FLOWN(r) ? r->beam_length : AMMO_DISTANCE_FLOWN(r);
            PaddedVec start;
            PaddedVec end;

            copy_vec3(&start.v, POSITION(a));
            point_behind(&end.v, &start.v, a, length);
            beam_set_endpoints(r->beam - 1, &start.v, &end.v, 1);
        }
    }
    {
        PaddedVec at;

        copy_vec3(&at.v, POSITION(a));
        if (r->life_frames > 0) {
            /* the count holds while the player is dead (inferred: flags bit 0x200000 is set with death) */
            if (ACTOR_HEALTH(controlled_actor) > 0 || !(controlled_actor->flags & 0x200000))
                r->life_frames--;
            if (r->life_frames == 0)
                AMMO_TARGET(a) = 0;
        }
        if (a == (Actor *)guided_projectile) {
            float length = a->box_size_z;
            PaddedVec eye;

            point_ahead(&eye.v, &at.v, a, length);
            camera_place_at_point(&game_camera, &eye.v);
            if (!(a->flags & 2) && player_scope_pending_end == 0)
                r->life_frames = 0;
        }
        if (!(r->flags & 0x40000000) && r->life_frames != 0)
            return;
        if (r->flags & 2) {
            /* what it hangs on, else its owner */
            void *holder = a->attach ? ((Attach *)a->attach)->parent : 0;

            if (!holder)
                holder = a->owner;
            if (holder) {
                PaddedVec level;

                copy_vec3(&level.v, &a->pos);
                level.v.x = 0.0f;
                level.v.z = 0.0f;
                copy_vec3(&a->pos, &level.v);
                a->flags |= ACTOR_MOVED;
            }
        }
        if (!(r->flags & 0x40000000))
            ammo_detonate(a, r);
        if (r->trail >= 0)
            fx_emitter_disable(r->trail);
        if (r->light) {
            actor_delete((Actor *)r->light);
            r->light = 0;
        }
        actor_delete(a);
        if (AMMO_TARGET(a) && (AMMO_TARGET(a)->kind == KIND_NPC || AMMO_TARGET(a)->kind == KIND_CREATURE) && ((r->alt_shot && r->alt_creature_hit_sound) || r->creature_hit_sound)) {
            weapon_play_impact_variant(AMMO_TARGET(a), (r->alt_shot && r->alt_creature_hit_sound) ? r->alt_creature_hit_sound : r->creature_hit_sound);
        } else {
            PaddedVec where;

            copy_vec3(&where.v, POSITION(a));
            weapon_play_impact(&where.v, (r->alt_shot && r->alt_hit_sound) ? r->alt_hit_sound : r->hit_sound);
        }
        actor_sound_stop(r->sound_loop, 0.0f);
    }
}
