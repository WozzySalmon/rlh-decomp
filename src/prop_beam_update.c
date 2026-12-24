/* prop_beam_update 0x12c6a8: a prop's beam, each update while the prop has one: with the beam off it releases it;
 * otherwise it traces 500 units from the prop's joint 2 (or its position) along its heading (beam_trace_hit),
 * moves or creates the beam to the hit point, and at the end puts a decal and a sound (further than width^2/16
 * from the last decal) and sparks, and hurts and pushes aside a creature or character it hits (message 0xa with
 * beam_damage, sounds, an optional second hit). (verified from the disassembly) */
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

/* the original reaches these gp-relative: this file's own data (OWN; scripts/own_fix.py, 2026-11-21) */
OWN(0x40f6c0, int prop_beam_ready);

void prop_beam_update(Actor *actor)
{
    PropData *p = (PropData *)(ACTOR_DATA(actor));
    RwV3d start, end, dir, point, normal;
    Actor *hit;
    int kind, reply;
    float width;
    void *frame;
    RwV3d *q;

    if (!prop_beam_ready) {
        prop_beam_last_decal.x = 0.0f;
        prop_beam_last_decal.y = 0.0f;
        prop_beam_last_decal.z = 0.0f;
        prop_beam_ready = 1;
    }
    if (actor == 0)
        return;
    if (p->sound_on == 0) {
        beam_release(p->beam_handle);
        return;
    }
    frame = anim_find_frame_by_id(actor->anim, 2);
    if (frame) {
        frame_world_position(frame, &start);
    } else {
        q = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
        start.x = q->x; start.y = q->y; start.z = q->z;
    }
    if (actor->attach) {
        RwMatrix *m = path_point_position(actor->attach);

        dir.x = m->at.x; dir.y = m->at.y; dir.z = m->at.z;
    } else {
        dir.x = actor->forward.x; dir.y = actor->forward.y; dir.z = actor->forward.z;
    }
    end.x = start.x + dir.x * 500.0f;
    end.y = start.y + dir.y * 500.0f;
    end.z = start.z + dir.z * 500.0f;
    hit = 0;
    kind = beam_trace_hit(actor, &start, &end, &hit, &point, &normal);
    if (kind == 0) {
        beam_release(p->beam_handle);
        beam_trace_hit(actor, &start, &end, &hit, &point, &normal);
        return;
    }
    width = p->beam_width * 0.5f;
    if (beam_set_endpoints(p->beam_handle, &start, &point, 1) == 0) {
        RwV3d s2, e2;
        unsigned int colour;

        colour = (unsigned int)p->beam_colour[2] | ((unsigned int)p->beam_colour[1] << 8)
               | ((unsigned int)p->beam_colour[0] << 16) | 0x80000000u;
        s2 = start;
        e2 = point;
        p->beam_handle = beam_create(&s2, width, &e2, width, *(RwRGBA *)&colour, width, 1, 1.0f, 0.0f);
    }
    if (p->beam_sparks != 0) {
        if (hit == 0) {
            RwV3d d;

            d.x = point.x - prop_beam_last_decal.x;
            d.y = point.y - prop_beam_last_decal.y;
            d.z = point.z - prop_beam_last_decal.z;
            if (width * width * 0.0625f < d.x * d.x + d.y * d.y + d.z * d.z) {
                unsigned char colour_a[4], colour_b[4];

                *(int *)colour_a = *(int *)&prop_beam_decal_colour;
                memset(colour_b, 0, 4);
                colour_b[3] = 0x80;
                if (kind == 3) {
                    colour_b[3] = 0x20;
                    colour_b[2] = 0xff;
                    colour_b[0] = 0xff;
                    colour_b[1] = 0xff;
                }
                if (p->handle_a == 0)
                    p->handle_a = actor_play_sound(p->beam_end_sound, 0, (int)&point, 0.0f, 0.0f, 0);
                else
                    actor_sound_move(p->handle_a, &point);
                decal_add(&point, 6, &normal, colour_a, colour_b, width * 0.25f);
                prop_beam_last_decal = point;
            }
        }
        impact_sparks(&point, 3, 0x14, 0, 0, 0, 0, 2.0f, 4.905f);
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
        reply = 0;
        actor_send_message(hit, actor, MSG_IS_DOWN, (int)&reply, 0);
        if (reply == 0 && (hit->kind - KIND_PLAYER < 2U || (hit->kind == KIND_CREATURE && hit->type != 0x29))) {
            RwV3d *hp, *lp;
            RwV3d pos, closest, push;
            float v[4] __attribute__((aligned(16)));
            float t, radius;

            actor_send_message(hit, actor, MSG_HIT, (int)&damage, 0);
            hp = hit->attach ? actor_target_position(hit->attach) : &hit->pos;
            pos.x = hp->x;
            pos.y = hp->y;
            pos.z = hp->z;
            t = beam_segment_param(&start, &end, &pos);
            closest.x = start.x + t * (end.x - start.x);
            closest.y = pos.y;
            closest.z = start.z + t * (end.z - start.z);
            v[0] = pos.x - closest.x;
            v[1] = pos.y - pos.y;
            v[2] = pos.z - closest.z;
            v[3] = 0.0f;
            __asm__ __volatile__(
                "lqc2 $vf5, 0(%0)\n\t"
                "vmul.xyz $vf4, $vf5, $vf5\n\t"
                "vaddy.x $vf4, $vf4, $vf4\n\t"
                "vaddz.x $vf4, $vf4, $vf4\n\t"
                "vrsqrt Q, $vf0w, $vf4x\n\t"
                "vwaitq\n\t"
                "vmulq.xyz $vf5, $vf5, Q\n\t"
                "vnop\n\t"
                "sqc2 $vf5, 0(%0)"
                : : "r"(v) : "memory");
            radius = ((Body *)hit->body)->radius + 0.05f;
            push.x = v[0] * radius;
            push.y = v[1] * radius;
            push.z = v[2] * radius;
            lp = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
            hit->last_pos.x = lp->x;
            hit->flags2 |= 0x40000;
            hit->last_pos.y = lp->y;
            hit->last_pos.z = lp->z;
            pos.x = closest.x + push.x;
            pos.y = closest.y + push.y;
            pos.z = closest.z + push.z;
            actor_set_body_position(hit, &pos);
            actor_play_sound(rand_int_range(p->beam_hit_sound, p->beam_hit_sound + 2), hit, 0, 0.0f, 0.0f, 0);
            if (p->beam_second_hit != 0)
                actor_send_message(hit, actor, MSG_HIT, (int)&second, 0);
        }
    }
}
