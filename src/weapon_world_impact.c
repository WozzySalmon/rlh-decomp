/* weapon_world_impact 0x1468a8: a shot hits the world at `position` with
 * surface `normal`. Unless hit_kind is 9 it leaves a decal (dark, or pale
 * and twice the size for kind 3; none for kind 4) with 40 sparks, then
 * 3 sparks thrown along the holder's forward; hit_kind 9 leaves a decal of
 * two fixed colours instead. Then plays one of three hit sounds there (the
 * alternate when mode_flags is negative and it is set). */
#include "weapon.h"

float rand_bell(void);   /* 0x1cf778 */
RwV3d *path_point_position(void *attach);   /* 0x192970 */
void *memset(void *s, int c, unsigned int n);

void decal_add(RwV3d *position, int type, RwV3d *normal, unsigned char *colour, unsigned char *colour2, float size);   /* 0x1deb98 */
void impact_sparks(RwV3d *position, int a1, int count, unsigned char *colour, RwV3d *normal, RwV3d *direction, int a6, float f12, float f13);   /* 0x1c43f0 */

void weapon_world_impact(Weapon *weapon, RwV3d *position, RwV3d *normal, int kind)
{
    Actor *actor = &weapon->actor;
    unsigned char colour[4];
    unsigned char colour2[4];
    RwV3d direction;
    RwV3d *forward;
    float size;
    int sound;

    if (weapon->hit_kind != 9) {
        if (kind != 4) {
            memset(colour, 0, 4);
            colour[3] = 255;
            size = (rand_bell() * 0.5f + 1.0f) * 0.02500000037252903f;
            if (kind == 3) {
                size += size;
                colour[3] = 0x40;
                colour[2] = 255;
                colour[0] = 255;
                colour[1] = 255;
            }
            decal_add(position, (weapon->mode_flags & 0x100) ? 6 : 10, normal, colour, 0, size);
            impact_sparks(position, 6, 0x28, colour, 0, 0, 1, 0.5f, 0.9810000658035278f);
        }
        if (actor->attach)
            forward = (RwV3d *)((char *)path_point_position(actor->attach) + 0x20);
        else
            forward = &actor->forward;
        direction.x = forward->x;
        direction.y = forward->y;
        direction.z = forward->z;
        impact_sparks(position, 3, 8, 0, normal, &direction, 0, 2.0f, 4.90500020980835f);
    } else {
        colour[0] = impact_colour_a[0]; colour[1] = impact_colour_a[1];
        colour[2] = impact_colour_a[2]; colour[3] = impact_colour_a[3];
        colour2[0] = impact_colour_b[0]; colour2[1] = impact_colour_b[1];
        colour2[2] = impact_colour_b[2]; colour2[3] = impact_colour_b[3];
        if (kind == 3) {
            colour[2] = 255;
            colour[1] = 255;
        }
        decal_add(position, 6, normal, colour, colour2, 0.10000000149011612f);
    }
    sound = weapon->hit_sound;
    if ((int)weapon->mode_flags < 0 && weapon->alt_hit_sound)
        sound = weapon->alt_hit_sound;
    weapon_play_impact(position, sound);
}
