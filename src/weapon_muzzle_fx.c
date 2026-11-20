/* weapon_muzzle_fx 0x1479e0: UNCHECKED (match_check.py: NO MATCH, 169 words differ, ours 218 words, original 224;
 * without the pin the colour word leaves s2, the zero is copied, and the loads and stores that volatile casts held
 * in order move; 2026-11-20: was a forced match, its twelve register pins, 23 empty asms and six volatile casts
 * dropped by the owner's rule of 2026-11-19).
 * The forced match's notes: one tied copy before each product's extra-input tie, and no ties
 * on the from reloads, puts both products and the q17 copy around the alpha division as the original has them.
 * A shot at the weapon's muzzle. Type 0x129 starts
 * its loop effect and sound (primary: once, guarded by state bit 0; alternate:
 * every shot). Other weapons whose mode_flags have 0x200 (and not 0x40 on an
 * alternate shot): optionally a smoke streak (0x800), a flash light actor
 * (made once, then moved and re-fired), and the muzzle effect. */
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

void weapon_muzzle_fx(Weapon *weapon, int alt)
{
    Actor *actor = &weapon->actor;
    char *d = ACTOR_DATA(actor);   /* a Weapon's record: its model word at +0x168 */
    RwV3d muzzle;
    unsigned int colour_word;
    unsigned int flags;
    float fp0;
    float zero;

    if (!weapon_muzzle_position(weapon, &muzzle))
        return;

    if (*(int *)(d + WEP_OFF(kind)) == 297) {
        int sound, handle;
        if (alt) {
            zero = 0.0f;
            handle = effect_start(actor, *(int *)(d + WEP_OFF(alt_fire_effect)), zero, &muzzle, 1, 0);
            sound = *(int *)(d + WEP_OFF(alt_fire_sound));
            *(int *)(d + WEP_OFF(effect_handle)) = handle;
            weapon_loop_sound = actor_play_sound(sound, actor, 0, zero, zero, 0);
        } else {
            *(unsigned int *)(d + WEP_OFF(state_flags)) |= 2;
            if (!((*(unsigned int *)(d + WEP_OFF(state_flags)) ^ 1) & 1))
                return;
            zero = 0.0f;
            handle = effect_start(actor, *(int *)(d + WEP_OFF(fire_effect)), zero, &muzzle, 1, 0);
            sound = *(int *)(d + WEP_OFF(fire_sound));
            *(unsigned int *)(d + WEP_OFF(state_flags)) |= 1;
            *(int *)(d + WEP_OFF(effect_handle)) = handle;
            weapon_loop_sound = actor_play_sound(sound, actor, 0, zero, zero, 0);
        }
        return;
    }

    flags = *(unsigned int *)(d + WEP_OFF(mode_flags));
    if (alt) {
        if (flags & 0x40)
            return;
        if (!(flags & 0x200))
            return;
    } else {
        if (!(flags & 0x200))
            return;
    }
    colour_word = 0xffffff;

    if (flags & 0x800) {
        unsigned char colour[4];
        RwV3d from, back, pos, scaled;
        RwV3d *f;
        float fx;
        float quarter;
        float rx, ry;
        float sx, sy, q17, q18;
        float px, py, pz;

        if (*(int *)(d + WEP_OFF(field_238)) & 1)
            return;
        colour[2] = *(unsigned char *)(d + WEP_OFF(tint));
        colour[1] = *((unsigned char *)(d + WEP_OFF(tint)) + 1);
        colour[0] = *(unsigned int *)(d + WEP_OFF(tint)) >> 16;
        colour[3] = 0xff;
        if (actor->attach) {
            f = (RwV3d *)((char *)path_point_position(actor->attach) + 0x20);
            fx = f->x;
            from.x = fx;
        } else {
            f = &actor->forward;
            fx = f->x;
            from.x = fx;
        }
        from.y = f->y;
        from.z = f->z;
        quarter = 0.25f;
        rx = *(float *)&from.x;
        ry = *(float *)&from.y;
        fp0 = *(float *)&from.z;
        sy = ry * quarter;
        q17 = quarter;
        sx = rx * quarter;
        quarter = fp0 * quarter;
        q18 = q17;
        px = muzzle.x;
        rx = -rx;

        py = muzzle.y;
        ry = -ry;

        pz = muzzle.z;
        fp0 = -fp0;

        pos.x = px;
        back.x = rx;
        back.y = ry;
        back.z = fp0;
        pos.y = py;
        pos.z = pz;
        scaled.x = sx;
        scaled.y = sy;
        scaled.z = quarter;
        shot_smoke_streak(0.019999999552965164f, 0.3333333432674408f, 0.0f, 1.3200000524520874f,
                          (float)(-(int)colour[3]) / 0.3333333432674408f, q17, q18,
                          &pos, &back, colour, (int)&scaled);
    }

    { Actor *old_light = *(Actor **)(d + WEP_OFF(effect_actor));
      fp0 = muzzle.x;
      if (!old_light) {
        Actor *light;
        MuzzleLightRecord *record;
        void *where;
        int kind;

        if (*(unsigned int *)(d + WEP_OFF(mode_flags)) & 0x900)
            colour_word = *(unsigned int *)(d + WEP_OFF(tint));
        muzzle_light_template((int)colour_word, 1.0f, 3.0f);
        record = &muzzle_light_record;
        where = &actor->right;
        if (actor->attach) {
            where = path_point_position(actor->attach);
            kind = record->kind;
        } else {
            kind = record->kind;
        }
        light = actor_create(KIND_LIGHT, kind, &muzzle, where, &muzzle_light_record, 0, 0);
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
        Actor *light = old_light;
        RwV3d *pos = &light->pos;
        *(int *)&light->flags = 0;
        *(float *)&pos->x = muzzle.x;
        pos->y = muzzle.y;
        pos->z = muzzle.z;
        actor_send_message(light, light, MSG_START, 0, 0);
    } }
    *(float *)(d + WEP_OFF(effect_timer)) = 0.13333334028720856f;
    effect_stop(*(int *)(d + WEP_OFF(effect_handle)), 0);
    {
        float tail_zero = 0.0f;
        int effect = alt ? *(int *)(d + WEP_OFF(alt_fire_effect)) : *(int *)(d + WEP_OFF(fire_effect));
        Actor *tail_actor = actor;
        *(int *)(d + WEP_OFF(effect_handle)) = effect_start(tail_actor, effect, tail_zero, &muzzle, 1, 0);
    }
}
