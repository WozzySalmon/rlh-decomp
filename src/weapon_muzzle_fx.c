/* weapon_muzzle_fx 0x1479e0: byte for byte the original's (match_check.py: MATCH, 2026-11-25).
 * A shot at the weapon's muzzle. Type 0x129 starts its loop effect and sound (primary: once, guarded by state
 * bit 0; alternate: every shot). Other weapons whose mode_flags have 0x200 (and not 0x40 on an alternate shot):
 * optionally a smoke streak (0x800), a flash light actor (made once, then moved and re-fired), and the muzzle
 * effect. */
#include "effect.h"
#include "actor_kind.h"
#include "actor_create.h"
#include "attach.h"
#include "ammo.h"
#include "effect_start.h"
#include "light.h"
#include "path.h"
#include "weapon.h"

/* A weapon field's offset in the record ACTOR_DATA gives (Weapon's own part,
 * which begins at model, +0x168), written from Weapon's member names. The
 * original builds that base once (addiu s0,actor,360) and adds these. */
#define WEP_OFF(field) ((unsigned int)&((Weapon *)0)->field - (unsigned int)&((Weapon *)0)->model)

static __inline__ void v3_copy(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void v3_scale(RwV3d *dst, RwV3d *src, float s)
{
    dst->x = src->x * s;
    dst->y = src->y * s;
    dst->z = src->z * s;
}

static __inline__ void v3_negate(RwV3d *dst, RwV3d *src)
{
    dst->x = -src->x;
    dst->y = -src->y;
    dst->z = -src->z;
}

void weapon_muzzle_fx(Weapon *weapon, int alt)
{
    Actor *actor = &weapon->actor;
    char *d = ACTOR_DATA(actor);   /* a Weapon's record: its model word at +0x168 */
    RwV3d muzzle;
    unsigned int colour_word;

    if (!weapon_muzzle_position(weapon, &muzzle))
        return;

    if (*(int *)(d + WEP_OFF(kind)) == 297) {
        if (alt) {
            *(int *)(d + WEP_OFF(effect_handle)) = effect_start(
                actor, *(int *)(d + WEP_OFF(alt_fire_effect)), &muzzle, 1, 0.0f, 0);
            weapon_loop_sound = actor_play_sound(*(int *)(d + WEP_OFF(alt_fire_sound)), actor, 0, 0.0f, 0.0f, 0);
        } else {
            *(unsigned int *)(d + WEP_OFF(state_flags)) |= 2;
            if (!((*(unsigned int *)(d + WEP_OFF(state_flags)) ^ 1) & 1))
                return;
            *(int *)(d + WEP_OFF(effect_handle)) = effect_start(
                actor, *(int *)(d + WEP_OFF(fire_effect)), &muzzle, 1, 0.0f, 0);
            *(unsigned int *)(d + WEP_OFF(state_flags)) |= 1;
            weapon_loop_sound = actor_play_sound(*(int *)(d + WEP_OFF(fire_sound)), actor, 0, 0.0f, 0.0f, 0);
        }
        return;
    }

    if (alt && (*(unsigned int *)(d + WEP_OFF(mode_flags)) & 0x40))
        return;
    if (!(*(unsigned int *)(d + WEP_OFF(mode_flags)) & 0x200))
        return;

    colour_word = 0xffffff;
    if (*(unsigned int *)(d + WEP_OFF(mode_flags)) & 0x800) {
        unsigned char colour[4];
        RwV3d from, back, pos, scaled;
        unsigned int tint;

        if (*(int *)(d + WEP_OFF(burst_shots)) & 1)
            return;
        tint = *(unsigned int *)(d + WEP_OFF(tint));
        colour[2] = *(unsigned char *)(d + WEP_OFF(tint));
        colour[1] = *((unsigned char *)(d + WEP_OFF(tint)) + 1);
        colour[0] = (tint >> 16) & 0xff;
        colour[3] = 0xff;
        if (actor->attach)
            v3_copy(&from, (RwV3d *)((char *)path_point_position(actor->attach) + 0x20));
        else
            v3_copy(&from, &actor->forward);
        v3_negate(&back, &from);
        v3_copy(&pos, &muzzle);
        v3_scale(&scaled, &from, 0.25f);
        shot_smoke_streak(&pos, &back, colour, 0.02f, 1.0f / 3.0f, 0.0f, 1.32f,
                          (float)(-(int)colour[3]) / (1.0f / 3.0f), 0.25f, (int)&scaled, 0.25f);
    }

    if (!*(Actor **)(d + WEP_OFF(effect_actor))) {
        Actor *light;

        if (*(unsigned int *)(d + WEP_OFF(mode_flags)) & 0x900)
            colour_word = *(unsigned int *)(d + WEP_OFF(tint));
        muzzle_light_template((int)colour_word, 1.0f, 3.0f);
        light = actor_create(KIND_LIGHT, muzzle_light_record.kind, &muzzle,
                             actor->attach ? path_point_position(actor->attach) : (void *)&actor->right,
                             &muzzle_light_record, 0, 0);
        { /* the new light's data block: the declaration slots it excludes,
           * its refresh-only flag, then the weapon remembers the actor */
            LightData *ld = (LightData *)ACTOR_DATA(light);
            ld->skip_decl[0] = -1;
            ld->skip_decl[1] = -1;
            ld->skip_decl[2] = -1;
            ld->refresh_only_global = 1;
            ld->skip_decl[3] = -1;
            *(Actor **)(d + WEP_OFF(effect_actor)) = light;
        }
    } else {
        Actor *light = *(Actor **)(d + WEP_OFF(effect_actor));
        *(int *)&light->flags = 0;
        v3_copy(&light->pos, &muzzle);
        actor_send_message(light, light, MSG_START, 0, 0);
    }
    *(float *)(d + WEP_OFF(effect_timer)) = 4.0f / 30.0f;
    effect_stop(*(int *)(d + WEP_OFF(effect_handle)), 0);
    if (alt)
        *(int *)(d + WEP_OFF(effect_handle)) = effect_start(
            actor, *(int *)(d + WEP_OFF(alt_fire_effect)), &muzzle, 1, 0.0f, 0);
    else
        *(int *)(d + WEP_OFF(effect_handle)) = effect_start(
            actor, *(int *)(d + WEP_OFF(fire_effect)), &muzzle, 1, 0.0f, 0);
}
