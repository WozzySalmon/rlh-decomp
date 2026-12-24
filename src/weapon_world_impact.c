/* weapon_world_impact 0x1468a8: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since the facing
 * vector is copied whole by an inline helper in both arms of the attach test (GCC merges the y and z tails, and x
 * lands in $f1)).
 * A shot hits the world at `position` with surface `normal`. Unless hit_kind is 9 it leaves a decal (dark, or pale
 * and twice the size for kind 3; none for kind 4) with 40 sparks, then 3 sparks thrown along the holder's forward;
 * hit_kind 9 leaves a decal of two fixed colours instead. Then plays one of three hit sounds there (the alternate
 * when mode_flags is negative and it is set). */
#include "decal.h"
#include "attach.h"
#include "weapon.h"
#include "fx.h"
#include "rand.h"



/* The weapon's data block from +0x168 (the original builds this base once);
 * offsets relative to the block, the Weapon offset in the comment. */
typedef struct WeaponImpactBlock {
    char unknown_00[0x1c];
    unsigned int mode_flags;     /* +0x1c = Weapon.mode_flags */
    char unknown_20[0x10];
    int hit_kind;                /* +0x30 = Weapon.hit_kind */
    char unknown_34[0x78];
    int hit_sound;               /* +0xac = Weapon.hit_sound */
    int alt_hit_sound;           /* +0xb0 = Weapon.alt_hit_sound */
} WeaponImpactBlock;

static __inline__ void copy_vec3(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

void weapon_world_impact(Weapon *weapon, RwV3d *position, RwV3d *normal, int kind)
{
    Actor *actor = &weapon->actor;
    WeaponImpactBlock *d = (WeaponImpactBlock *)ACTOR_DATA(actor);
    unsigned char colour[4];
    RwV3d direction;
    unsigned char colour2[4];
    float size;
    int sound;

    if (d->hit_kind != 9) {
        if (kind != 4) {
            int colour_size = 4;
            memset(colour, 0, colour_size);
            colour[3] = 255;
            size = (rand_bell() * 0.5f + 1.0f) * 0.02500000037252903f;
            if (kind == 3) {
                size += size;
                colour[3] = 0x40;
                colour[0] = 255;
                colour[1] = 255;
                colour[2] = 255;
            }
            decal_add(position, (d->mode_flags & 0x100) ? 6 : 10, normal, colour, 0, size);
            impact_sparks(position, 6, 0.5f, 0x28, 0.9810000658035278f, colour, 0, 0, 1);
        }
        if (actor->attach)
            copy_vec3(&direction, &((RwMatrix *)path_point_position(actor->attach))->at);
        else
            copy_vec3(&direction, &actor->forward);
        impact_sparks(position, 3, 2.0f, 8, 4.90500020980835f, 0, normal, &direction, 0);
    } else {
        memcpy(colour, impact_colour_a, 4);
        memcpy(colour2, impact_colour_b, 4);
        if (kind == 3) {
            colour[1] = 255;
            colour[2] = 255;
        }
        decal_add(position, 6, normal, colour, colour2, 0.10000000149011612f);
    }
    if ((int)d->mode_flags >= 0 || !(sound = d->alt_hit_sound))
        sound = d->hit_sound;
    weapon_play_impact(position, sound);
}
