/* weapon_muzzle_fx 0x1479e0: a shot at the weapon's muzzle. Type 0x129 starts
 * its loop effect and sound (primary: once, guarded by state bit 0; alternate:
 * every shot). Other weapons whose mode_flags have 0x200 (and not 0x40 on an
 * alternate shot): optionally a smoke streak (0x800), a flash light actor
 * (made once, then moved and re-fired), and the muzzle effect. */
#include "weapon.h"

int effect_start(Actor *actor, int id, float scale, RwV3d *position, int follow, int joint);   /* 0x17c480 */
void effect_stop(int handle, int a1);                                  /* 0x17d840 */
void muzzle_light_template(int word8, float word10, float word12);   /* 0x145280 */
Actor *actor_create(int kind, int a1, RwV3d *pos, void *matrix, void *data, int a5, int a6);   /* 0x18b988 */
RwV3d *path_point_position(void *attach);                              /* 0x192970 */
void shot_smoke_streak(float f12, float f13, float f14, float f15, float f16, float f17, float f18,
                       RwV3d *position, RwV3d *back, unsigned char *colour, RwV3d *scaled);   /* 0x1df3f8; arguments inferred from the disassembly */

void weapon_muzzle_fx(Weapon *weapon, int alt)
{
    Actor *actor = &weapon->actor;
    RwV3d muzzle;
    unsigned int colour_word;
    unsigned int flags;

    if (!weapon_muzzle_position(weapon, &muzzle))
        return;

    if (weapon->kind == 0x129) {
        int sound;
        if (!alt) {
            weapon->state_flags |= 2;
            if (!((weapon->state_flags ^ 1) & 1))
                return;
            weapon->effect_handle = effect_start(actor, weapon->fire_effect, 0.0f, &muzzle, 1, 0);
            sound = weapon->fire_sound;
            weapon->state_flags |= 1;
        } else {
            weapon->effect_handle = effect_start(actor, weapon->alt_fire_effect, 0.0f, &muzzle, 1, 0);
            sound = weapon->alt_fire_sound;
        }
        weapon_loop_sound = actor_play_sound(sound, actor, 0, 0, 0.0f, 0.0f);
        return;
    }

    flags = weapon->mode_flags;
    if (!((!alt || !(flags & 0x40)) && (flags & 0x200)))
        return;

    colour_word = 0xffffff;
    if (flags & 0x800) {
        unsigned char colour[4];
        RwV3d from, back, scaled, pos;
        RwV3d *f;

        if (weapon->field_238 & 1)
            return;
        colour[2] = weapon->tint;
        colour[1] = weapon->tint >> 8;
        colour[0] = weapon->tint >> 16;
        colour[3] = 0xff;
        if (actor->attach)
            f = (RwV3d *)((char *)path_point_position(actor->attach) + 0x20);
        else
            f = &actor->forward;
        from.x = f->x;
        from.y = f->y;
        from.z = f->z;
        scaled.x = from.x * 0.25f;
        scaled.y = from.y * 0.25f;
        scaled.z = from.z * 0.25f;
        back.x = -from.x;
        back.y = -from.y;
        back.z = -from.z;
        pos = muzzle;
        shot_smoke_streak(0.019999999552965164f, 0.3333333432674408f, 0.0f, 1.3200000524520874f,
                          (float)(-(int)colour[3]) / 0.3333333432674408f, 0.25f, 0.25f,
                          &pos, &back, colour, &scaled);
    }

    if (!weapon->effect_actor) {
        Actor *light;
        void *where;

        if (weapon->mode_flags & 0x900)
            colour_word = weapon->tint;
        muzzle_light_template(colour_word, 1.0f, 3.0f);
        where = &actor->right;
        if (actor->attach)
            where = path_point_position(actor->attach);
        light = actor_create(0x11, muzzle_light_record.kind, &muzzle, where, &muzzle_light_record, 0, 0);
        ACTOR_FIELD(light, int, 0x21c) = -1;
        ACTOR_FIELD(light, int, 0x1c0) = 1;
        weapon->effect_actor = light;
        ACTOR_FIELD(light, int, 0x210) = -1;
        ACTOR_FIELD(light, int, 0x214) = -1;
        ACTOR_FIELD(light, int, 0x218) = -1;
    } else {
        Actor *light = weapon->effect_actor;
        light->flags = 0;
        light->pos.x = muzzle.x;
        light->pos.y = muzzle.y;
        light->pos.z = muzzle.z;
        actor_send_message(light, light, 1, 0, 0);
    }
    weapon->effect_timer = 0.13333334028720856f;
    effect_stop(weapon->effect_handle, 0);
    weapon->effect_handle = effect_start(actor, alt ? weapon->alt_fire_effect : weapon->fire_effect, 0.0f, &muzzle, 1, 0);
}
