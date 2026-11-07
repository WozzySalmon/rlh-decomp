/* weapon_spawn_projectile 0x148558: fires one projectile (an ammo actor)
 * from a weapon. The type is the weapon's shell_kind (shell_kind_alt for
 * the alternate fire, mode_flags negative); 0 spawns nothing. Unless
 * `position` is given the shot starts at the muzzle and a line from the
 * holder to just past it is traced: a hit in the way makes the shot
 * detonate at once at the holder's position (the actor is deleted, 0
 * returned); anything else the trace reports returns 0. The aim matrix
 * comes from `dir` if given, else from the holder's matrix, turned to face
 * `target`'s answer to message 0x7e when it is within ~16 degrees. Type
 * 128 also adds a wave at the muzzle. Several shots at once (burst
 * counter >= 2) scatter the aim by bell-curved angles. The new actor's
 * record is the weapon's numbers (or a copy of `tmpl`), its sound is
 * started, and message 1 is sent to it. */
#include "weapon.h"
#include "ammo.h"
#include "attach.h"
#include "player.h"
#include "rand.h"

void RwMatrixMultiply(RwMatrix *dst, RwMatrix *a, RwMatrix *b);   /* 0x23d018 */
void wave_add_near(RwMatrix *m);       /* 0x186810 */
void wave_add_near_alt(RwMatrix *m);   /* 0x186918 */


static void normalize_vu0(RwV3d *v)
{
    float t[4] __attribute__((aligned(16)));

    t[0] = v->x; t[1] = v->y; t[2] = v->z; t[3] = 0.0f;
    __asm__ __volatile__(
        "lqc2 $vf5, %0\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vrsqrt Q, $vf0w, $vf4x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz $vf5, $vf5, Q\n\t"
        "vnop\n\t"
        "sqc2 $vf5, %0\n\t"
        : "+m"(t));
    v->x = t[0]; v->y = t[1]; v->z = t[2];
}

Actor *weapon_spawn_projectile(Weapon *w, Actor *target, RwV3d *position, RwV3d *dir, AmmoRecord *tmpl)
{
    Actor *wa = &w->actor;
    void *attach = wa->attach;
    int alt = (int)w->mode_flags < 0;
    int hit = 0;
    int hit_actor = 0;
    int burst;
    int type;
    RwV3d muzzle;
    RwMatrix M;
    Actor *shot;
    AmmoRecord *r;
    unsigned int mode;

    if (alt) {
        burst = 1;
        if (w->alt_burst_limit >= 2)
            burst = w->alt_counter;
        type = w->shell_kind_alt;
    } else {
        burst = 1;
        if (w->burst_limit >= 2)
            burst = w->field_238;
        type = w->shell_kind;
    }
    if (type == 0)
        return 0;

    if (position) {
        muzzle = *position;
    } else {
        RwV3d from, to, apoint, point;
        float dx, dz;
        RwV3d *src;
        Actor *owner, *shooter;
        int res;

        weapon_muzzle_position(w, &muzzle);
        owner = attach ? ((Attach *)attach)->parent : wa->owner;
        shooter = wa;
        if (owner) {
            shooter = owner;
            src = owner->attach ? actor_target_position(owner->attach) : &owner->pos;
        } else {
            src = attach ? actor_target_position(attach) : &wa->pos;
        }
        from.x = src->x;
        from.y = muzzle.y;
        from.z = src->z;
        dx = muzzle.x - src->x;
        dz = muzzle.z - src->z;
        to.x = from.x + dx * 1.1f;
        to.y = from.y + (muzzle.y - muzzle.y) * 1.1f;
        to.z = from.z + dz * 1.1f;
        res = weapon_trace(shooter, &from, &to, &hit_actor, &apoint, &point, 0, 0);
        if (res == 1)
            hit = 1;
        else if (res != 0)
            return 0;
    }

    if (dir) {
        matrix_from_direction(&M, dir);
    } else if (target && !position) {
        RwV3d reply, n, fwd;
        RwV3d *f;

        actor_send_message(target, wa, 0x7e, (int)&reply, 0);
        n.x = reply.x - muzzle.x;
        n.y = reply.y - muzzle.y;
        n.z = reply.z - muzzle.z;
        normalize_vu0(&n);
        f = attach ? (RwV3d *)((char *)path_point_position(attach) + 0x20) : &wa->forward;
        fwd = *f;
        if (0.96f < n.x * fwd.x + n.y * fwd.y + n.z * fwd.z)
            matrix_from_direction(&M, &n);
        else
            matrix_copy(&M, attach ? (void *)path_point_position(attach) : (void *)&wa->right);
    } else {
        matrix_copy(&M, attach ? (void *)path_point_position(attach) : (void *)&wa->right);
    }

    if (type == 128) {
        RwMatrix R, wm;

        R.flags = 0x20003;
        R.right = wave_rows[0].v;
        R.up = wave_rows[1].v;
        R.at = wave_rows[2].v;
        R.pos.x = 0.0f; R.pos.y = 0.0f; R.pos.z = 0.0f;
        wm = M;
        wm.pos = muzzle;
        RwMatrixMultiply(&wm, &R, &wm);
        if (alt)
            wave_add_near_alt(&wm);
        else
            wave_add_near(&wm);
    }

    if (burst >= 2) {
        float spread = (float)w->field_238 / 5.0f;
        int pitch = (int)(spread * rand_bell() * 2048.0f / 360.0f);
        int yaw = (int)(spread * rand_bell() * 2048.0f / 360.0f);
        RwMatrix T;

        matrix_turn_y(&T, attach ? (RwMatrix *)path_point_position(attach) : (RwMatrix *)&wa->right, yaw);
        matrix_turn_x(&M, &T, pitch);
    }

    shot = ammo_create(type, &muzzle, &M);
    r = &((Ammo *)shot)->r;
    r->sound_loop = actor_play_sound(r->wac, shot, 0, 0, 0.0f, 0.0f);

    mode = w->mode_flags;
    if (tmpl == 0) {
        r->wa4 = w->field_21c;
        r->w64 = w->hit_sound;
        r->wa8 = w->field_220;
        r->wa0 = w->alt_hit_sound;
        if (!alt) {
            r->w98 = 0;
            r->w34 = (int)w->field_1a4;
            r->w1c = w->damage;
            r->f30 = w->field_1a0;
            if (w->hit_kind != 0)
                r->w20 = w->hit_kind;
        } else {
            r->w98 = 1;
            r->w34 = (int)w->alt_field_1d4;
            r->w1c = w->alt_damage;
            r->f30 = w->alt_field_1d0;
            if (w->alt_hit_kind != 0)
                r->w20 = w->alt_hit_kind;
            if (mode & 0x2000) {
                r->life_frames = -1;
                r->speed = 8.0f;
                player_scope_zoom = (int)shot;
            }
        }
    } else {
        int trail = r->trail;
        RwV3d *f = shot->attach ? (RwV3d *)((char *)path_point_position(shot->attach) + 0x20) : &shot->forward;
        RwV3d fwd = *f;
        int *to = (int *)r;
        int *from = (int *)tmpl;
        int i;

        for (i = 0; i < AMMO_RECORD_SIZE / 4; i++)
            to[i] = from[i];
        r->trail = trail;
        r->velocity.x = tmpl->speed * fwd.x;
        r->velocity.y = tmpl->speed * fwd.y;
        r->velocity.z = tmpl->speed * fwd.z;
    }

    if (r->type == 110) {
        r->f2c = 4.0f;
    } else {
        float f = r->f30;
        if (r->w34 != 0)
            f = f * 4.0f;
        r->f2c = f;
    }
    if (mode & 0x900) {
        r->flags |= 4;
        r->tint = w->tint;
    } else {
        r->tint = (r->flags & 0x34) ? w->tint : 0xffffff;
    }

    if (w->lock_target && (mode & 0x400) && wa != (Actor *)player_scope_zoom) {
        if (w->lock_duration == 0.0f || w->lock_timer == 0.0f)
            ACTOR_FIELD(shot, Actor *, 0x27c) = target;
        else
            ACTOR_FIELD(shot, Actor *, 0x27c) = 0;
    } else {
        ACTOR_FIELD(shot, Actor *, 0x27c) = target;
    }

    actor_send_message(shot, wa, 1, 0, 0);
    shot->owner = attach ? ((Attach *)attach)->parent : wa->owner;

    if (hit) {
        RwV3d *tp = attach ? actor_target_position(attach) : &wa->pos;
        RwV3d p = *tp;

        shot->flags |= ACTOR_MOVED;
        ACTOR_FIELD(shot, int, 0x27c) = hit_actor;
        shot->pos = p;
        ammo_detonate(shot, r);
        actor_delete(shot);
        return 0;
    }
    return shot;
}
