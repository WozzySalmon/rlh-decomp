/* weapon_update 0x145b58: per-update upkeep of a weapon. Counts the wait
 * timers (+0x230, +0x234) and the effect timer (+0x244) down by 1/30 and
 * deletes the effect actor when its time is up. Asks its holder (message
 * 0x5a); when it gives no answer of 0 the weapon recharges (when it has a
 * recharge rate and room) and clears +0x260. For type 0x129 it handles
 * the loop sound and effect flags. A running beam (+0x250) is traced from
 * the muzzle 60 units along the holder's forward and re-aimed, or let go
 * when the trace hits nothing or the beam is gone. Finally a running
 * effect (+0x248) follows the muzzle. */
#include "weapon.h"

#define TICK 0.03333333507180214f   /* 1/30 (0x3d088889) */

int beam_active(int handle);                                   /* 0x1c6d70 */
void beam_release(int handle);                                 /* 0x1c6d48 */
int beam_set_endpoints(int handle, RwV3d *from, RwV3d *to, int a3);   /* 0x1c5978 */
void frame_set_matrix(RwMatrix *source, RwMatrix *out);        /* 0x1cfc18 */
RwMatrix *RwMatrixUpdate(RwMatrix *matrix);                    /* 0x23d1a8 */
void effect_set_matrix(int handle, RwMatrix *matrix);          /* 0x17d910 */
void effect_stop(int handle, int a1);                          /* 0x17d840 */
RwV3d *path_point_position(void *attach);                      /* 0x192970 */

void weapon_update(Weapon *weapon)
{
    Actor *actor = &weapon->actor;
    RwV3d muzzle;
    int answer;
    int flags;
    void *attach;
    Actor *holder;

    if (0.0f < weapon->wait)
        weapon->wait = weapon->wait - TICK;
    if (0.0f < weapon->alt_wait)
        weapon->alt_wait = weapon->alt_wait - TICK;
    if (0.0f < weapon->effect_timer)
        weapon->effect_timer = weapon->effect_timer - TICK;
    if (weapon->effect_actor && weapon->effect_timer <= 0.0f) {
        actor_delete(weapon->effect_actor);
        weapon->effect_actor = 0;
    }

    attach = actor->attach;
    holder = attach ? *(Actor **)((char *)attach + 0x10) : 0;
    if (holder || actor->owner) {
        if (!holder)
            holder = actor->owner;
        actor_send_message(holder, actor, 0x5a, (int)&answer, 0);
    } else {
        answer = 1;
    }
    if (answer == 0) {
        if (weapon->field_224 > 0 && weapon->ammo < weapon->capacity)
            weapon_recharge((char *)weapon + 0x168);
        weapon->reload_pending = -1;
    }

    if (actor->type == 0x129) {
        flags = weapon->state_flags;
        if ((flags & 3) == 1) {
            effect_stop(weapon->effect_handle, 0);
            weapon->state_flags = flags & ~1;
            actor_sound_stop(weapon_loop_sound, 0.4000000059604645f);
            flags = weapon->state_flags;
        }
        weapon->state_flags = flags & ~3;
    }

    if (weapon->beam) {
        if (!weapon_beam_suspended) {
            if (beam_active(weapon->beam - 1)) {
                RwV3d end, point, normal_out, forward, scaled, *f;
                int hit_actor;
                Actor *shooter;

                weapon_muzzle_position(weapon, &muzzle);
                if (actor->attach)
                    f = (RwV3d *)((char *)path_point_position(actor->attach) + 0x20);
                else
                    f = &actor->forward;
                forward.x = f->x; forward.y = f->y; forward.z = f->z;
                scaled.x = forward.x * 60.0f;
                scaled.y = forward.y * 60.0f;
                scaled.z = forward.z * 60.0f;
                end.x = muzzle.x + scaled.x;
                end.y = muzzle.y + scaled.y;
                end.z = muzzle.z + scaled.z;
                if (actor->attach)
                    shooter = *(Actor **)((char *)actor->attach + 0x10);
                else
                    shooter = actor->owner;
                if (!weapon_trace(shooter, &muzzle, &end, &hit_actor, &normal_out, &point, 0, 0)) {
                    beam_release(weapon->beam - 1);
                    weapon->beam = 0;
                } else if (!beam_set_endpoints(weapon->beam - 1, &muzzle, &normal_out, 0)) {
                    weapon->beam = 0;
                }
            } else {
                weapon->beam = 0;
            }
        }
    }

    if (weapon_muzzle_position(weapon, &muzzle)) {
        RwMatrix m;
        int effect = weapon->effect_handle;

        if (actor->attach)
            frame_set_matrix((RwMatrix *)path_point_position(actor->attach), &m);
        else
            frame_set_matrix((RwMatrix *)((char *)actor + 0x60), &m);
        m.pos.x = muzzle.x;
        m.pos.y = muzzle.y;
        m.pos.z = muzzle.z;
        RwMatrixUpdate(&m);
        effect_set_matrix(effect, &m);
    }
}
