/* weapon_fire_feedback 0x1456c8: marks the weapon as having fired
 * (mode_flags bit 0x40000000), plays its fire sound (the alternate one
 * when `alt`) unless it is type 0x129, and, when `rumble`, shakes the pad:
 * fixed strengths for the types 0x11f-0x122 and 0x124, else a strength
 * from the shot's damage plus a random -20..20, capped to 0..255, with a
 * duration from the damage too; doubled for the types 0x12c-0x12d. */
#include "weapon.h"

int rand_int_range(int low, int high);   /* 0x1cf6a0 */

void weapon_fire_feedback(Weapon *weapon, int rumble, int alt)
{
    Actor *actor = &weapon->actor;
    int type = weapon->kind;
    float base, strength, duration, limit;

    if (!(weapon->mode_flags & 0x40000000))
        weapon->mode_flags |= 0x40000000;
    if (type != 0x129) {
        if (!alt)
            actor_play_sound(weapon->fire_sound, actor, 0, 0, 0.0f, 0.0f);
        else
            actor_play_sound(weapon->alt_fire_sound, actor, 0, 0, 0.0f, 0.0f);
    }
    if (!rumble)
        return;
    if (type == 0x11f) {
        rumble_large(0, 200, 0.05999999865889549f, 0.0f);
        return;
    }
    if ((unsigned int)(type - 0x120) < 2) {
        rumble_large(0, 255, 0.05999999865889549f, 0.0f);
        return;
    }
    if (type == 0x122) {
        rumble_large(0, 0x87, 0.23999999463558197f, 3.0f);
        return;
    }
    if (type == 0x124) {
        if (!alt)
            rumble_large(0, 255, 0.11999999731779099f, 0.0f);
        else
            rumble_large(0, 255, 0.23999999463558197f, 0.0f);
        return;
    }
    if (!alt)
        base = (float)weapon->damage;
    else
        base = (float)weapon->alt_damage;
    strength = base * rumble_strength_scale + (float)rand_int_range(-20, 20);
    if (255.0f < strength)
        strength = 255.0f;
    if (strength < 0.0f)
        strength = 0.0f;
    limit = rumble_duration_cap + rumble_duration_base;
    duration = base * rumble_duration_scale * rumble_duration_cap + rumble_duration_base;
    if (limit < duration)
        duration = limit;
    if (duration < 0.0f)
        duration = 0.0f;
    if ((unsigned int)(type - 0x12c) < 2) {
        strength += strength;
        duration += duration;
    }
    rumble_large(0, (int)strength, duration, 0.0f);
}
