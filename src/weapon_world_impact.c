/* weapon_world_impact 0x1468a8: UNCHECKED (match_check.py: NO MATCH, 16 words differ, ours 139 words, original
 * 139, ours 139 words, original
 * 139; the facing read keeps the vector's x in $f0 where the original has $f1 (the pattern of
 * actor_aim_at_target), and the y and z copies move after the argument moves where the original puts them before;
 * 2026-11-20: was a forced match, its register pin and empty asm dropped by the owner's rule of 2026-11-19). The
 * forced match's notes: the block base at actor +0x168 gives the block-relative offsets, memset takes its size
 * from a named local, the x copy is a pinned float with a memory barrier after the stores, and impact_colour_a/b
 * are AT_ABS (the game builds their addresses, so the %hi parts are separate registers).
 * A shot hits the world at `position` with
 * surface `normal`. Unless hit_kind is 9 it leaves a decal (dark, or pale
 * and twice the size for kind 3; none for kind 4) with 40 sparks, then
 * 3 sparks thrown along the holder's forward; hit_kind 9 leaves a decal of
 * two fixed colours instead. Then plays one of three hit sounds there (the
 * alternate when mode_flags is negative and it is set). */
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

void weapon_world_impact(Weapon *weapon, RwV3d *position, RwV3d *normal, int kind)
{
    Actor *actor = &weapon->actor;
    WeaponImpactBlock *d = (WeaponImpactBlock *)ACTOR_DATA(actor);
    unsigned char colour[4];
    RwV3d direction;
    unsigned char colour2[4];
    RwV3d *forward;
    float size;
    float fx;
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
            impact_sparks(position, 6, 0x28, colour, 0, 0, 1, 0.5f, 0.9810000658035278f);
        }
        if (actor->attach) {
            forward = (RwV3d *)((char *)path_point_position(actor->attach) + 0x20);
            fx = forward->x;
        } else {
            forward = &actor->forward;
            fx = forward->x;
        }
        direction.y = forward->y;
        direction.x = fx;
        direction.z = forward->z;
        impact_sparks(position, 3, 8, 0, normal, &direction, 0, 2.0f, 4.90500020980835f);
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
