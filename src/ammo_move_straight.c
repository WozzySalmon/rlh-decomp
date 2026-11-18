/* ammo_move_straight 0x14d068: moves a projectile one update along its
 * velocity (steered when flag 0x1000 homes or flag 0x400 follows a target),
 * traces the step, and on a hit either stops on the actor, sticks in the
 * wall or (flag 0x40) bounces off it; a free flight leaves a smoke streak
 * for flag 0x10. Verified from the disassembly; roles inferred. */
#include "ammo.h"
#include "attach.h"
#include "gameplay.h"
#include "player.h"
#include "weapon.h"
#include "decal.h"


/* Stays here: only lays out this function's 16-byte stack slots (a vector and a word each). */
typedef struct Slot { RwV3d v; float pad; } Slot;

#define POSITION(a) ((a)->attach ? actor_target_position((a)->attach) : &(a)->pos)

/* normalise a slot in place on VU0 (as ammo_init does) */
#define NORMALISE(s) \
    __asm__ __volatile__( \
        "lqc2 $vf5, %0\n\t" \
        "vmul.xyz $vf4, $vf5, $vf5\n\t" \
        "vaddy.x $vf4, $vf4, $vf4\n\t" \
        "vaddz.x $vf4, $vf4, $vf4\n\t" \
        "vrsqrt Q, $vf0w, $vf4x\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz $vf5, $vf5, Q\n\t" \
        "vnop\n\t" \
        "sqc2 $vf5, %0" \
        : "=m"(s) : "0"(s))

void ammo_move_straight(Actor *a)
{
    AmmoRecord *r = &((Ammo *)a)->r;
    /* the original's 208-byte block of locals: slots of a vector and a word, 16 bytes each */
    Slot S[13] __attribute__((aligned(16)));
    RwV3d *p;
    float f20;
    int hit;
    unsigned int flags;

    S[0].v = r->velocity;
    p = POSITION(a);
    S[1].v = *p;
    flags = r->flags;
    if (flags & 0x1000) {
        ammo_homing_move(&S[2].v, a);
        S[0].v = S[2].v;
    } else if (AMMO_TARGET(a) && (flags & 0x400) && a != (Actor *)guided_projectile) {
        ammo_steer_to_target(&S[2].v, a);
        S[0].v = S[2].v;
    } else {
        S[0].v.x = S[0].v.x * 0.03333333507180214f;
        S[0].v.y = S[0].v.y * 0.03333333507180214f;
        S[0].v.z = S[0].v.z * 0.03333333507180214f;
    }
    f20 = AMMO_WORD88(r);
    AMMO_WORD88(r) = f20 + r->speed * 0.03333333507180214f;
    S[2].v.x = S[1].v.x + S[0].v.x;
    S[2].v.y = S[1].v.y + S[0].v.y;
    S[2].v.z = S[1].v.z + S[0].v.z;
    *(int *)&S[12] = 0;
    hit = weapon_trace(a->owner, &S[1].v, &S[2].v, (int *)&S[12], &S[3].v, &S[4].v, 0, 1);

    if (hit <= 0) {
        a->pos = S[2].v;
        a->flags |= ACTOR_MOVED;
        if (r->word6c) {
            Actor *child = (Actor *)r->word6c;

            child->pos = S[2].v;
            child->flags |= ACTOR_MOVED;
        }
        if ((r->flags & 0x10) && (int)f20 != (int)AMMO_WORD88(r)) {
            if (a->attach)
                p = (RwV3d *)((char *)path_point_position(a->attach) + 0x20);
            else
                p = &a->forward;
            S[5].v = *p;
            *(unsigned char *)&S[6] = r->tint >> 16;
            ((unsigned char *)&S[6])[1] = (r->tint >> 8) & 0xff;
            ((unsigned char *)&S[6])[2] = r->tint & 0xff;
            ((unsigned char *)&S[6])[3] = 128;
            shot_smoke_streak(0.10000000149011612f, 1.0f, 0.0f, 1.0f, -128.0f, 0.25f, 0.25f,
                              &S[2].v, &S[5].v, (unsigned char *)&S[6], 0);   /* arguments reordered to the header's: the code's register allocation differs (open: recheck with swap_check) */
        }
        return;
    }
    if (*(int *)&S[12]) {
        a->pos = S[3].v;
        a->flags |= ACTOR_MOVED;
        AMMO_TARGET(a) = *(Actor **)&S[12];
        r->life_frames = 0;
        return;
    }

    if (!(flags & 0x100000)) {
        if (hit != 4) {
            unsigned char *c1 = (unsigned char *)&S[5];
            unsigned char *c2 = (unsigned char *)&S[6];

            memset(c2, 0, 4);
            c1[0] = ammo_colour_impact[0]; c1[1] = ammo_colour_impact[1];
            c1[2] = ammo_colour_impact[2]; c1[3] = ammo_colour_impact[3];
            c2[3] = 128;
            if (hit == 3) {
                c2[3] = 32;
                c2[2] = 255;
                c2[0] = 255;
                c2[1] = 255;
            }
            decal_add(&S[3].v, 6, &S[4].v, c1, c2, 0.10000000149011612f);
            flags = r->flags;
        }
    }
    if (!(flags & 0x40)) {
        S[7].v.x = S[0].v.x * 0.009999999776482582f;
        S[7].v.y = S[0].v.y * 0.009999999776482582f;
        S[7].v.z = S[0].v.z * 0.009999999776482582f;
        S[3].v.x = S[3].v.x - S[7].v.x;
        S[3].v.y = S[3].v.y - S[7].v.y;
        S[3].v.z = S[3].v.z - S[7].v.z;
        r->velocity = S[4].v;
        AMMO_TARGET(a) = *(Actor **)&S[12];
        r->life_frames = 0;
    } else {
        S[9].v = S[4].v;
        S[10].v = r->velocity;
        S[5].v = r->velocity;
        vec3_reflect(&S[8].v, &S[9].v, &S[10].v);
        S[3].v.x = S[3].v.x + S[8].v.x * 0.03333333507180214f;
        S[3].v.y = S[3].v.y + S[8].v.y * 0.03333333507180214f;
        S[3].v.z = S[3].v.z + S[8].v.z * 0.03333333507180214f;
        r->velocity = S[8].v;
        AMMO_WORD88(r) = r->speed * 0.03333333507180214f;
        S[9].v.x = S[8].v.x * 0.03333333507180214f;
        S[9].v.y = S[8].v.y * 0.03333333507180214f;
        S[9].v.z = S[8].v.z * 0.03333333507180214f;
        if (r->flags & 0x100) {
            S[9].v = S[8].v;
            NORMALISE(S[9]);
            S[8].v = S[9].v;
            if (AMMO_TARGET(a)) {
                float d;

                actor_send_message(AMMO_TARGET(a), a, MSG_AIM_POINT, (int)&S[9].v, 0);
                S[11].v.x = S[9].v.x - S[1].v.x;
                S[11].v.y = S[9].v.y - S[1].v.y;
                S[11].v.z = S[9].v.z - S[1].v.z;
                S[10].v = S[11].v;
                NORMALISE(S[11]);
                S[10].v = S[11].v;
                d = S[11].v.x * S[8].v.x + S[11].v.y * S[8].v.y + S[11].v.z * S[8].v.z;
                if (0.866f < d) {
                    S[8].v = S[11].v;
                    r->velocity.x = S[11].v.x * r->speed;
                    r->velocity.y = S[11].v.y * r->speed;
                    r->velocity.z = S[11].v.z * r->speed;
                }
            }
            weapon_orient_to_direction(a, &S[8].v);
        }
        p = POSITION(a);
        S[9].v = *p;
        weapon_play_impact(&S[9].v, (r->w98 && r->wa0) ? r->wa0 : r->w64);
    }
    a->pos = S[3].v;
    a->flags |= ACTOR_MOVED;
}
