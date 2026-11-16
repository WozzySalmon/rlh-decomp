/* weapon_fire_feedback 0x1456c8: byte for byte the original's (match_check.py: MATCH, 2026-11-14, the data block
 * base at actor +0x168 gives the block-relative offsets and the kind is reloaded at each test, the four rumble
 * globals are OWN, and the strength caps are conditional expressions (bc1f with both arms' moves) where the
 * duration caps are plain ifs (bc1tl)).
 * Marks the weapon as having fired
 * (mode_flags bit 0x40000000), plays its fire sound (the alternate one
 * when `alt`) unless it is type 0x129, and, when `rumble`, shakes the pad:
 * fixed strengths for the types 0x11f-0x122 and 0x124, else a strength
 * from the shot's damage plus a random -20..20, capped to 0..255, with a
 * duration from the damage too; doubled for the types 0x12c-0x12d. */
#include "weapon.h"
#include "rand.h"

/* The weapon's data block at actor +0x168, the words this function reads
 * (offsets from the block; the Weapon member's offset in the comment). */
typedef struct WeaponFeedbackData {
    char unknown_00[0x0c];
    int kind;                    /* +0x0c kind (+0x174) */
    char unknown_10[0x1c - 0x10];
    unsigned int mode_flags;     /* +0x1c mode_flags (+0x184) */
    char unknown_20[0x2c - 0x20];
    int damage;                  /* +0x2c damage (+0x194) */
    char unknown_30[0x5c - 0x30];
    int alt_damage;              /* +0x5c alt_damage (+0x1c4) */
    char unknown_60[0xa0 - 0x60];
    int fire_sound;              /* +0xa0 fire_sound (+0x208) */
    int alt_fire_sound;          /* +0xa4 alt_fire_sound (+0x20c) */
} WeaponFeedbackData;

OWN(0x40f86c, float rumble_strength_scale);
OWN(0x40f870, float rumble_duration_base);
OWN(0x40f874, float rumble_duration_cap);
OWN(0x40f878, float rumble_duration_scale);

void weapon_fire_feedback(Weapon *weapon, int rumble, int alt)
{
    Actor *actor = &weapon->actor;
    WeaponFeedbackData *d = (WeaponFeedbackData *)ACTOR_DATA(actor);
    float base, strength, duration, limit;

    if (!(d->mode_flags & 0x40000000))
        d->mode_flags |= 0x40000000;
    if (d->kind != 0x129) {
        if (!alt)
            actor_play_sound(d->fire_sound, actor, 0, 0.0f, 0.0f, 0);
        else
            actor_play_sound(d->alt_fire_sound, actor, 0, 0.0f, 0.0f, 0);
    }
    if (!rumble)
        return;
    if (d->kind == 0x11f) {
        rumble_large(0, 200, 0.05999999865889549f, 0.0f);
        return;
    }
    if ((unsigned int)(d->kind - 0x120) < 2) {
        rumble_large(0, 255, 0.05999999865889549f, 0.0f);
        return;
    }
    if (d->kind == 0x122) {
        rumble_large(0, 0x87, 0.23999999463558197f, 3.0f);
        return;
    }
    if (d->kind == 0x124) {
        if (!alt)
            rumble_large(0, 255, 0.11999999731779099f, 0.0f);
        else
            rumble_large(0, 255, 0.23999999463558197f, 0.0f);
        return;
    }
    if (!alt)
        base = (float)d->damage;
    else
        base = (float)d->alt_damage;
    strength = base * rumble_strength_scale + (float)rand_int_range(-20, 20);
    strength = (255.0f < strength) ? 255.0f : strength;
    strength = (strength < 0.0f) ? 0.0f : strength;
    limit = rumble_duration_cap + rumble_duration_base;
    duration = base * rumble_duration_scale * rumble_duration_cap + rumble_duration_base;
    if (limit < duration)
        duration = limit;
    if (duration < 0.0f)
        duration = 0.0f;
    if ((unsigned int)(d->kind - 0x12c) < 2) {
        strength += strength;
        duration += duration;
    }
    rumble_large(0, (int)strength, duration, 0.0f);
}
