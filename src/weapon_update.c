/* weapon_update 0x145b58: byte for byte the original's (match_check.py: MATCH, 2026-11-16, the original's frame,
 * data-block base and statement/store order, with register pins for the beam block).
 * per-update upkeep of a weapon. Counts the wait
 * timers (+0x230, +0x234) and the effect timer (+0x244) down by 1/30 and
 * deletes the effect actor when its time is up. Asks its holder (message
 * 0x5a); when it gives no answer of 0 the weapon recharges (when it has a
 * recharge rate and room) and clears +0x260. For type 0x129 it handles
 * the loop sound and effect flags. A running beam (+0x250) is traced from
 * the muzzle 60 units along the holder's forward and re-aimed, or let go
 * when the trace hits nothing or the beam is gone. Finally a running
 * effect (+0x248) follows the muzzle. */
#include "attach.h"
#include "weapon.h"
#include "renderware.h"
#include "fx.h"
#include "light.h"
#include "effect.h"

OWN(0x40f850, int weapon_loop_sound);
OWN(0x40f738, int scope_view_active);

#define TICK 0.03333333507180214f   /* 1/30 (0x3d088889) */
/* The weapon's own data block (actor + 0x168), reached through one base. The raw offsets name these
 * Weapon fields: 0x24 ammo, 0x44 capacity, 0xbc field_224, 0xd8 effect_actor, 0xdc effect_timer,
 * 0xe0 effect_handle, 0xe8 beam, 0xf8 reload_pending, 0xfc state_flags. */
#define WD_I(off) (*(int *)(d + (off)))
#define WD_F(off) (*(float *)(d + (off)))
#define WD_P(off) (*(void **)(d + (off)))

struct WeaponUpdateLocals {
    RwV3d muzzle; float pad;
    RwMatrix area;
    RwV3d scaled; float pad_scaled;
    RwV3d forward; float pad_forward;
    int answer, hit_actor;
};

void weapon_update(Weapon *weapon)
{
    /* nudge: the original keeps the actor in s1 and its data block in s0 */
    register Actor *actor asm("$17") = (Actor *)weapon;
    register char *d asm("$16") = ACTOR_DATA(actor);
    struct WeaponUpdateLocals L __attribute__((aligned(16)));

    float zero = 0.0f;
    Actor *holder;
    int loop_sound;

    asm volatile("" : "=r"(d) : "0"(d));   /* nudge: materialise d before its first use */

    if (zero < WD_F(0xc8))
        WD_F(0xc8) = WD_F(0xc8) - TICK;
    if (zero < WD_F(0xcc))
        WD_F(0xcc) = WD_F(0xcc) - TICK;
    if (zero < WD_F(0xdc))
        WD_F(0xdc) = WD_F(0xdc) - TICK;
    if (WD_P(0xd8) && WD_F(0xdc) <= zero) {
        actor_delete(WD_P(0xd8));
        WD_P(0xd8) = 0;
    }

    holder = 0;
    if (actor->attach)
        holder = *(Actor **)((char *)actor->attach + 0x10);   /* Attach.parent */
    if (!holder)
        holder = actor->owner;
    if (holder)
        actor_send_message(holder, actor, MSG_IS_FIRING, (int)&L.answer, 0);
    else
        L.answer = 1;
    if (L.answer == 0) {
        if (WD_I(0xbc) > 0 && WD_I(0x24) < WD_I(0x44))
            weapon_recharge(d);
        WD_I(0xf8) = -1;
    }

    if (actor->type == 0x129) {
        if ((WD_I(0xfc) & 3) == 1) {
            effect_stop(WD_I(0xe0), 0);
            loop_sound = weapon_loop_sound;
            WD_I(0xfc) &= -2;
            actor_sound_stop(loop_sound, 0.4000000059604645f);
        }
        WD_I(0xfc) &= -3;
    }

    if (WD_I(0xe8)) {
        if (!scope_view_active) {
            if (beam_active(WD_I(0xe8) - 1)) {
                weapon_muzzle_position((Weapon *)actor, &L.muzzle);
                {
                RwV3d *f;
                RwMatrix *frame;
                register float dir_x asm("$f1");  /* nudge: the direction x value stays in f1 */
                register float sx asm("$f4"), sy asm("$f5"), sz asm("$f2");  /* nudge: scale in f4/f5/f2 */
                register float mz asm("$f3"), mx asm("$f0"), my asm("$f1");  /* nudge: muzzle words in f3/f0/f1 */
                register float rz asm("$f3"), rx asm("$f0"), ry asm("$f1");  /* nudge: the sums stay in those registers */
                int shooter;
                void *attach = actor->attach;
                register RwV3d *muzzle asm("$18") = &L.muzzle;  /* nudge: the original reads the muzzle through s2 */

                if (actor->attach) {
                    frame = (RwMatrix *)path_point_position(actor->attach);
                    f = &frame->at;
                    dir_x = f->x;
                    attach = *(void * volatile *)&actor->attach;   /* reload: the original reads it in this arm */
                } else {
                    f = &actor->forward;
                    dir_x = f->x;
                }
                L.forward.x = dir_x;
                L.forward.y = f->y;
                L.forward.z = f->z;
                /* nudge: the tied asm emits no instruction; the original reloads the stored direction. */
                asm volatile("" : "=m"(L.forward) : "0"(L.forward));
                sx = L.forward.x; sy = L.forward.y; sz = L.forward.z;
                L.scaled.x = sx * 60.0f;
                L.scaled.y = sy * 60.0f;
                L.scaled.z = sz * 60.0f;
                /* volatile keeps the three loads in the original's z, x, y order */
                mz = *(volatile float *)&muzzle->z; mx = *(volatile float *)&muzzle->x; my = *(volatile float *)&muzzle->y;
                rz = mz + L.scaled.z;
                rx = mx + L.scaled.x;
                ry = my + L.scaled.y;
                ((RwV3d *)&L.area.pos)->x = rx;
                ((RwV3d *)&L.area.pos)->y = ry;
                ((RwV3d *)&L.area.pos)->z = rz;
                ((RwV3d *)&L.area.up)->z = rz;
                ((RwV3d *)&L.area.up)->x = rx;
                ((RwV3d *)&L.area.up)->y = ry;
                if (attach)
                    shooter = *(Actor **)((char *)attach + 0x10);   /* Attach.parent */
                else
                    shooter = actor->owner;
                if (!weapon_trace(shooter, &L.muzzle, (RwV3d *)&L.area.up,
                                  &L.hit_actor, (RwV3d *)&L.area,
                                  (RwV3d *)&L.area.at, 0, 0)) {
                    beam_release(WD_I(0xe8) - 1);
                    WD_I(0xe8) = 0;
                } else if (!beam_set_endpoints(WD_I(0xe8) - 1, &L.muzzle,
                                               (RwV3d *)&L.area, 0)) {
                    WD_I(0xe8) = 0;
                }
                }
            } else {
                WD_I(0xe8) = 0;
            }
        }
    }

    if (weapon_muzzle_position((Weapon *)actor, &L.muzzle)) {
        RwMatrix *frame;
        int effect = WD_I(0xe0);

        if (actor->attach)
            frame = (RwMatrix *)path_point_position(actor->attach);
        else
            frame = (RwMatrix *)((char *)actor + 0x60);
        frame_set_matrix(frame, &L.area);
        L.area.pos = L.muzzle;
        RwMatrixUpdate(&L.area);
        effect_set_matrix(effect, &L.area);
    }
}
