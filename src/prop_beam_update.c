/* prop_beam_update 0x12c6a8: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since its frame is
 * scoped 16-byte vectors, each beam end goes to beam_create with its width, and it is built as C++; the answer to
 * MSG_IS_DOWN is not cleared first, as the original leaves it).
 * A prop's beam, each update while the prop has one: with the beam off it releases it; otherwise it traces 500 units
 * from the prop's joint 2 (or its position) along its heading (beam_trace_hit), moves or creates the beam to the hit
 * point, and at the end puts a decal and a sound (further than width^2/16 from the last decal) and sparks, and hurts
 * and pushes aside a creature or character it hits (message 0xa with beam_damage, sounds, an optional second hit).
 * (verified from the disassembly) */
#define BUILT_AS_CXX
#include "gameplay.h"
#include "actor_kind.h"
#include "creature.h"
#include "camera_actor.h"
#include "decal.h"
#include "fx.h"
#include "rand.h"
#include "anim.h"
#include "body.h"
#include "player.h"
#include "system.h"
#include "maths.h"

/* the original reaches these gp-relative: this file's own data (OWN; scripts/own_fix.py, 2026-11-21) */
OWN(0x40f6c0, int prop_beam_ready);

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

static __inline__ void sub_vec3(RwV3d *dst, RwV3d *a, RwV3d *b)
{
    dst->x = a->x - b->x;
    dst->y = a->y - b->y;
    dst->z = a->z - b->z;
}

static __inline__ void scale_vec3(RwV3d *dst, RwV3d *v, float k)
{
    dst->x = v->x * k;
    dst->y = v->y * k;
    dst->z = v->z * k;
}

static __inline__ void add_vec3(RwV3d *dst, RwV3d *a, RwV3d *b)
{
    dst->x = a->x + b->x;
    dst->y = a->y + b->y;
    dst->z = a->z + b->z;
}

/* o = v x k + w, worked out in a vector of its own. */
static __inline__ void set_scale_add(RwV3d *o, RwV3d *v, float k, RwV3d *w)
{
    RwV3d r;
    RwV3d p;

    scale_vec3(&p, v, k);
    add_vec3(&r, &p, w);
    copy_vec3(o, &r);
}

/* o = a + b, worked out in a vector of its own. */
static __inline__ void set_add(RwV3d *o, RwV3d *a, RwV3d *b)
{
    RwV3d r;

    add_vec3(&r, a, b);
    copy_vec3(o, &r);
}

void prop_beam_update(Actor *actor)
{
    PropData *p = (PropData *)ACTOR_DATA(actor);
    PaddedVec start;
    PaddedVec dir;
    PaddedVec point;
    PaddedVec end;
    PaddedVec normal;
    Actor *hit;
    int kind;
    int reply;
    float width;
    void *frame;

    if (!prop_beam_ready) {
        prop_beam_last_decal.y = prop_beam_last_decal.x = 0.0f;
        prop_beam_ready = 1;
        prop_beam_last_decal.z = 0.0f;
    }
    if (actor == 0)
        return;
    if (p->sound_on == 0) {
        beam_release(p->beam_handle);
        return;
    }
    frame = anim_find_frame_by_id(actor->anim, 2);
    if (frame)
        frame_world_position(frame, &start.v);
    else
        copy_vec3(&start.v, actor->attach ? actor_target_position(actor->attach) : &actor->pos);
    {
        PaddedVec f;

        if (actor->attach)
            copy_vec3(&f.v, &((RwMatrix *)path_point_position(actor->attach))->at);
        else
            copy_vec3(&f.v, &actor->forward);
        copy_vec3(&dir.v, &f.v);
    }
    {
        PaddedVec r;
        PaddedVec d;

        scale_vec3(&d.v, &dir.v, 500.0f);
        add_vec3(&r.v, &start.v, &d.v);
        copy_vec3(&end.v, &r.v);
    }
    hit = 0;
    kind = beam_trace_hit(actor, &start.v, &end.v, &hit, &point.v, &normal.v);
    if (kind == 0) {
        beam_release(p->beam_handle);
        beam_trace_hit(actor, &start.v, &end.v, &hit, &point.v, &normal.v);
        return;
    }
    width = p->beam_width * 0.5f;
    if (beam_set_endpoints(p->beam_handle, &start.v, &point.v, 1) == 0) {
        RwRGBA colour;
        PaddedVec a;
        PaddedVec b;

        colour.blue = *(unsigned int *)p->beam_colour;
        colour.green = (*(unsigned int *)p->beam_colour & 0xff00) >> 8;
        colour.red = *(unsigned int *)p->beam_colour >> 16;
        colour.alpha = 128;
        copy_vec3(&a.v, &start.v);
        copy_vec3(&b.v, &point.v);
        p->beam_handle = beam_create(&a.v, width, &b.v, width, colour, width, 1, 1.0f, 0.0f);
    }
    if (p->beam_sparks != 0) {
        if (hit == 0) {
            PaddedVec d;

            sub_vec3(&d.v, &point.v, &prop_beam_last_decal);
            if (width * width * 0.0625f < d.v.x * d.v.x + d.v.y * d.v.y + d.v.z * d.v.z) {
                RwRGBA colour_a;
                RwRGBA colour_b;

                colour_a = prop_beam_decal_colour;
                memset(&colour_b, 0, 4);
                colour_b.alpha = 128;
                if (kind == 3) {
                    colour_b.alpha = 32;
                    colour_b.red = 255;
                    colour_b.green = 255;
                    colour_b.blue = 255;
                }
                if (p->handle_a == 0)
                    p->handle_a = actor_play_sound(p->beam_end_sound, 0, (int)&point, 0.0f, 0.0f, 0);
                else
                    actor_sound_move(p->handle_a, &point.v);
                decal_add(&point.v, 6, &normal.v, (unsigned char *)&colour_a, (unsigned char *)&colour_b, width * 0.25f);
                copy_vec3(&prop_beam_last_decal, &point.v);
            }
        }
        impact_sparks(&point.v, 3, 20, 0, 0, 0, 0, 2.0f, 4.905f);
    }
    if (hit != 0 && p->beam_damage > 0) {
        CreatureHit damage;
        CreatureHit second;

        damage.damage = p->beam_damage;
        damage.type = 2;
        damage.joint = 0x446;
        second.damage = p->beam_second_amount;
        second.type = 0xc;
        second.joint = 0x446;
        actor_send_message(hit, actor, MSG_IS_DOWN, (int)&reply, 0);
        if (reply == 0 && (hit->kind == KIND_PLAYER || hit->kind == KIND_NPC || (hit->kind == KIND_CREATURE && hit->type != 0x29))) {
            PaddedVec pos;
            PaddedVec closest;
            PaddedVec push;
            float t;

            actor_send_message(hit, actor, MSG_HIT, (int)&damage, 0);
            copy_vec3(&pos.v, hit->attach ? actor_target_position(hit->attach) : &hit->pos);
            t = beam_segment_param(&start.v, &end.v, &pos.v);
            {
                PaddedVec line;

                sub_vec3(&line.v, &end.v, &start.v);
                closest.v.x = start.v.x + t * line.v.x;
                closest.v.y = pos.v.y;
                closest.v.z = start.v.z + t * line.v.z;
            }
            sub_vec3(&push.v, &pos.v, &closest.v);
            vec3_normalize_inline(&push.v);
            scale_vec3(&push.v, &push.v, ((Body *)hit->body)->radius + 0.05f);
            copy_vec3(&hit->last_pos, actor->attach ? actor_target_position(actor->attach) : &actor->pos);
            hit->flags2 |= 0x40000;
            set_add(&pos.v, &closest.v, &push.v);
            actor_set_body_position(hit, &pos.v);
            actor_play_sound(rand_int_range(p->beam_hit_sound, p->beam_hit_sound + 2), hit, 0, 0.0f, 0.0f, 0);
            if (p->beam_second_hit != 0)
                actor_send_message(hit, actor, MSG_HIT, (int)&second, 0);
        }
    }
}
