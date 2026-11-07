/* weapon_hitscan 0x148f10: fires one shot along `direction` from `from`
 * (500 units long). Spends the rounds and plays the feedback; a weapon
 * whose mode bit (0x20 primary, 0x40 alternate) says so spawns a projectile
 * (weapon_spawn_projectile) and returns what that returns. Otherwise traces
 * from the holder: an actor hit locks on (weapon_lock_on); a miss leaves a
 * shot trail and 8 sparks. Returns 0 in those cases (inferred). */
#include "weapon.h"

void impact_sparks(RwV3d *position, int a1, int count, unsigned char *colour, RwV3d *normal, RwV3d *direction, int a6, float f12, float f13);   /* 0x1c43f0 */
void weapon_fire_feedback(Weapon *weapon, int rumble, int alt);   /* 0x1456c8 */
void weapon_spend_rounds(Weapon *weapon);                         /* 0x148408 */
int weapon_spawn_projectile(Weapon *weapon, Actor *target, RwV3d *from, RwV3d *direction, int a4);   /* 0x148558 (args inferred) */
void weapon_lock_on(Weapon *weapon, Actor *hit, int a2, RwV3d *point, int a4);   /* 0x146ad8 (args inferred) */
void weapon_shot_trail(Weapon *weapon, RwV3d *normal, RwV3d *from, RwV3d *point);   /* 0x146230 (args inferred) */

int weapon_hitscan(Weapon *weapon, RwV3d *from, RwV3d *direction, Actor *target, int a4)
{
    Actor *actor = &weapon->actor;
    unsigned int flags = weapon->mode_flags;
    int alt = flags >> 31;
    int projectile = 0;
    RwV3d origin, end, scaled, actor_point, point, normal;
    Actor *hit;
    Actor *shooter;

    if (!alt) {
        if (flags & 0x20)
            projectile = 1;
    } else if (flags & 0x40) {
        projectile = 1;
    }
    origin = *from;
    scaled.x = direction->x * 500.0f;
    scaled.y = direction->y * 500.0f;
    scaled.z = direction->z * 500.0f;
    end.x = origin.x + scaled.x;
    end.y = origin.y + scaled.y;
    end.z = origin.z + scaled.z;
    actor_point = scaled;   /* the original's trace output slot starts with the scaled direction (inferred) */

    weapon_spend_rounds(weapon);
    weapon_fire_feedback(weapon, 0, alt);
    if (projectile)
        return weapon_spawn_projectile(weapon, target, from, direction, a4);

    shooter = actor->attach ? *(Actor **)((char *)actor->attach + 0x10) : actor->owner;
    weapon_trace(shooter, &origin, &end, (int *)&hit, &actor_point, &point, 0, 0);
    if (hit) {
        weapon_lock_on(weapon, hit, 0, &actor_point, 0);
        return 0;
    }
    normal = actor_point;
    weapon_shot_trail(weapon, &normal, from, &point);
    impact_sparks(&actor_point, 3, 8, 0, direction, &point, 0, 2.0f, 4.905000209808350f);
    return 0;
}
