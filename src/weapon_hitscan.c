/* weapon_hitscan 0x148f10: byte for byte the original's (match_check.py: MATCH, 2026-11-13, one `||` for the two
 * mode bits sharing `projectile = 1` (nested ifs give a sltu), the scaled direction written straight into the
 * trace's actor-point slot, and `hit` starting as `target` so one stack word serves both).
 * Fires one shot along `direction` from `from`
 * (500 units long). Spends the rounds and plays the feedback; a weapon
 * whose mode bit (0x20 primary, 0x40 alternate) says so spawns a projectile
 * (weapon_spawn_projectile) and returns what that returns. Otherwise traces
 * from the holder: an actor hit locks on (weapon_lock_on); a miss leaves a
 * shot trail and 8 sparks. Returns 0 in those cases (inferred). `hit` starts
 * as `target`: the same stack word holds the projectile path's target and the
 * trace's output slot (verified from the words), so the projectile path
 * passes it on. */
#include "weapon.h"
#include "attach.h"
#include "fx.h"


int weapon_hitscan(Weapon *weapon, RwV3d *from, RwV3d *direction, Actor *target, int a4)
{
    Actor *actor = &weapon->actor;
    unsigned int flags = weapon->mode_flags;
    int alt = flags >> 31;
    int projectile = 0;
    RwV3d origin, end, actor_point, point, normal;
    Actor *hit = target;
    Actor *shooter;

    if ((alt == 0 && (flags & 0x20)) || (alt != 0 && (flags & 0x40)))
        projectile = 1;
    origin.x = from->x;
    origin.y = from->y;
    origin.z = from->z;
    actor_point.x = direction->x * 500.0f;   /* the trace's actor-point slot holds direction * 500 before the call (verified) */
    actor_point.y = direction->y * 500.0f;
    actor_point.z = direction->z * 500.0f;
    end.x = origin.x + actor_point.x;
    end.y = origin.y + actor_point.y;
    end.z = origin.z + actor_point.z;

    weapon_spend_rounds(weapon);
    weapon_fire_feedback(weapon, 0, alt);
    if (projectile)
        return weapon_spawn_projectile(weapon, hit, from, direction, a4);

    shooter = actor->attach ? ((Attach *)actor->attach)->parent : actor->owner;
    weapon_trace(shooter, &origin, &end, (int *)&hit, &actor_point, &point, 0, 0);
    if (hit) {
        weapon_lock_on(weapon, hit, 0, &actor_point, 0);
        return 0;
    }
    normal.x = actor_point.x;
    normal.y = actor_point.y;
    normal.z = actor_point.z;
    weapon_shot_trail(weapon, &normal, from, &point);
    impact_sparks(&actor_point, 3, 2.0f, 8, 4.905000209808350f, 0, direction, &point, 0);
    return 0;
}
