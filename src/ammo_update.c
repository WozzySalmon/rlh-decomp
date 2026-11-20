/* ammo_update 0x14ddb0: one update of a projectile. Runs the first-update
 * set-up while the actor is hidden (flags & 2), feeds its particle or smoke
 * trail (types 119, 127, 129 and the effect of flag 0x8000), moves it
 * straight or ballistically, drives its beam, counts its life down, steers
 * the scope camera, and when the life is spent (or flag 0x40000000)
 * detonates, deletes it and plays its impact sound (verified from the
 * disassembly; roles of the tests inferred).
 * 2026-11-20: its register pin (the matrix in s0) dropped by the owner's rule of 2026-11-19; match_check.py: NO
 * MATCH, 445 words differ (446 with it); swap_check.py SAME without it.
 */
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


static __inline__ float vu0_length(RwMatrix *m)
{
    float r;
    __asm__ __volatile__(
        "lqc2 $vf5, %1\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vsqrt Q, $vf4x\n\t"
        "vwaitq\n\t"
        "cfc2 $8, $vi22\n\t"
        "mtc1 $8, %0"
        : "=f"(r) : "m"(*m) : "$8");
    return r;
}

#define v ((float *)&L.m.right)
#define POSITION(a) ((a)->attach ? actor_target_position((a)->attach) : &(a)->pos)

void ammo_update(Actor *a)
{
    AmmoRecord *r = &((Ammo *)a)->r;
    unsigned int flags;
    /* one 80-byte block of locals, as the original's frame: a position at +0, then 64 bytes (a matrix, or three vectors) at +16 */
    struct { RwV3d pos; float pad; RwMatrix m; } L __attribute__((aligned(16)));
    RwV3d *p;
    float f20;
    int s3, s4;
    RwMatrix *M;   /* s0: the original sets it only on some paths and ammo_detonate saves it */

    if (a->flags & 2)
        weapon_projectile_first_update(a);
    flags = r->flags;
    if (flags & 0x8000) {
        int handle = r->trail;

        M = &L.m;

        p = POSITION(a);
        L.pos.x = p->x; L.pos.y = p->y; L.pos.z = p->z;
        p = a->attach ? path_point_position(a->attach) : &a->right;
        frame_set_matrix((RwMatrix *)p, M);
        M->pos = L.pos;
        RwMatrixUpdate(M);
        effect_set_matrix(handle, M);
    } else if (r->type == 119 && r->trail >= 0) {
        L.pos.x = r->velocity.x; L.pos.y = r->velocity.y; L.pos.z = r->velocity.z;
        particle_set_colour_range(ammo_colour_type119_a, ammo_colour_type119_b);
        v[0] = 0.0f; v[1] = 0.0f; v[2] = 0.0f;
        p = POSITION(a);
        particle_trail_emit(r->trail, p, &L.pos, (RwV3d *)v, 10, 0.1666666716337204f, 0.25f, -1.0f);
    } else if (r->type == 129 && r->trail >= 0) {
        if (AMMO_ACTOR_0X270(a) < 2) {
            p = POSITION(a);
            smoke_trail_emit(r->trail, p, 5, 0.5f, 0.125f, -0.125f);
        } else {
            p = POSITION(a);
            smoke_trail_emit(r->trail, p, 5, 1.0f, 0.125f, 1.0f);
        }
    } else if (flags & 1) {
        M = &L.m;
        L.pos.x = r->velocity.x; L.pos.y = r->velocity.y; L.pos.z = r->velocity.z;
        v[0] = L.pos.x; v[1] = L.pos.y; v[2] = L.pos.z;
        f20 = vu0_length(M);
        if (r->trail >= 0) {
            v[0] = 0.0f;
            v[1] = -9.800000190734863f;
            v[2] = 0.0f;
            if (r->type == 127) {
                particle_set_colour_range(ammo_colour_type127_a, ammo_colour_type127_b);
                p = POSITION(a);
                particle_trail_emit(r->trail, p, &L.pos, (RwV3d *)v, 10, 0.1666666716337204f, 0.25f, -1.0f);
            } else {
                particle_set_colour_range(ammo_colour_default_a, ammo_colour_default_b);
                p = POSITION(a);
                particle_trail_emit(r->trail, p, &L.pos, (RwV3d *)v, 10, 1.0f, 0.10000000149011612f, 0.20000000298023224f);
            }
            flags = r->flags;
        }
        s3 = 0;
        if (a->owner)
            s3 = a->owner->kind == KIND_CREATURE;
        if (!(flags & 0x80)) {
            s4 = 0;
            p = POSITION(a);
            v[0] = p->x; v[1] = p->y; v[2] = p->z;
            if (weapon_any_actor_near((RwV3d *)v, s3, r->f30 * 0.5f))
                s4 = 1;
            else if (f20 < 1.0f)
                s4 = 1;
            if (s4)
                r->life_frames = 0;
        }
    }

    if (!(a->flags & 2) && !(r->flags & 2)) {
        if (r->flags & 1)
            ammo_move_ballistic(a);
        else
            ammo_move_straight(a);
        if (r->beam) {
            float length = AMMO_WORD88(r);

            M = (RwMatrix *)&L;   /* the original's s0 is the frame base here: right = start, up = end, at = offset, pos = forward */
            f20 = r->f58 < length ? r->f58 : length;
            p = POSITION(a);
            M->right.x = p->x; M->right.y = p->y; M->right.z = p->z;
            if (a->attach)
                p = &path_point_position(a->attach)->at;
            else
                p = &a->forward;
            M->pos.x = p->x; M->pos.y = p->y; M->pos.z = p->z;
            M->at.x = f20 * M->pos.x; M->at.y = f20 * M->pos.y; M->at.z = f20 * M->pos.z;
            M->up.x = M->right.x - M->at.x;
            M->up.y = M->right.y - M->at.y;
            M->up.z = M->right.z - M->at.z;
            beam_set_endpoints(r->beam - 1, &M->right, &M->up, 1);
        }
    }

    p = POSITION(a);
    L.pos.x = p->x; L.pos.y = p->y; L.pos.z = p->z;
    if (r->life_frames > 0) {
        int life = r->life_frames;

        /* the count holds while the player is dead (inferred: flags bit 0x200000 is set with death) */
        if (ACTOR_HEALTH(controlled_actor) > 0 || !(controlled_actor->flags & 0x200000)) {
            life--;
            r->life_frames = life;
        }
        if (life == 0)
            AMMO_TARGET(a) = 0;
    }
    if (a == (Actor *)guided_projectile) {
        float length = a->box_size_z;

        M = (RwMatrix *)&L;   /* as above: right = position, up = camera point, at = offset, pos = forward */
        if (a->attach)
            p = &path_point_position(a->attach)->at;
        else
            p = &a->forward;
        M->pos.x = p->x; M->pos.y = p->y; M->pos.z = p->z;
        M->at.x = length * M->pos.x; M->at.y = length * M->pos.y; M->at.z = length * M->pos.z;
        M->up.x = M->right.x + M->at.x;
        M->up.y = M->right.y + M->at.y;
        M->up.z = M->right.z + M->at.z;
        camera_place_at_point(&game_camera, &M->up);
        if (!(a->flags & 2)) {
            if (player_scope_pending_end == 0)
                r->life_frames = 0;
        }
    }
    flags = r->flags;
    if (!(flags & 0x40000000) && r->life_frames != 0)
        return;
    if (flags & 2) {
        Attach *attach = a->attach;
        int has = attach ? (int)attach->parent : 0;

        if (has || a->owner) {
            float y = a->pos.y;

            a->pos.x = 0.0f;
            a->pos.y = y;
            a->pos.z = 0.0f;
            a->flags |= ACTOR_MOVED;
            flags = r->flags;
        }
    }
    if (!(flags & 0x40000000))
        ammo_detonate(a, r);
    if (r->trail >= 0)
        fx_emitter_disable(r->trail);
    if (r->word6c) {
        actor_delete((Actor *)r->word6c);
        r->word6c = 0;
    }
    actor_delete(a);
    {
        Actor *target = AMMO_TARGET(a);
        int sound;

        if (target && (unsigned int)(target->kind - KIND_NPC) < 2 && ((r->w98 && r->wa8) || r->wa4)) {
            sound = (r->w98 && r->wa8) ? r->wa8 : r->wa4;
            weapon_play_impact_variant(target, sound);
        } else {
            p = POSITION(a);
            L.pos.x = p->x; L.pos.y = p->y; L.pos.z = p->z;
            if (r->w98 && r->wa0)
                sound = r->wa0;
            else
                sound = r->w64;
            weapon_play_impact(&L.pos, sound);
        }
    }
    actor_sound_stop(r->sound_loop, 0.0f);
}
