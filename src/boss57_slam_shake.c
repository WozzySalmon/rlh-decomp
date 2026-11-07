/* boss57_slam_shake 0x108138: boss 0x57's ground slam at `slam`. If
 * `target_pos` is within `radius` of it (3D), the controlled actor takes a
 * hit (message 10: damage + 0.5 truncated, type 12, joint 0) from the boss.
 * Then the camera shakes by `shake` scaled by 1 - d^2 / falloff^2, d the
 * ground-plane distance from the slam to the eye, when that is above 0
 * (verified). */
#include "creature.h"
#include "camera.h"
#include "sound.h"
#include "creature_update.h"

void boss57_slam_shake(Actor *boss, RwV3d *slam, RwV3d *target_pos, float radius, float damage, float shake, float falloff)
{
    RwV3d a, b, eye;
    CreatureHit hit;
    float dx, dz, amount;

    a = *slam;
    b = *target_pos;
    if (vu0_distance(&a, &b) < radius) {
        hit.type = 12;
        hit.joint = 0;
        hit.damage = (int)(damage + 0.5f);
        actor_send_message(controlled_actor, boss, 10, (int)&hit, 0);
    }
    camera_eye_position(&eye, &game_camera);
    dx = slam->x - eye.x;
    dz = slam->z - eye.z;
    amount = shake * (1.0f - (dx * dx + dz * dz) / (falloff * falloff));
    if (amount > 0.0f)
        camera_shake(&game_camera, amount, 0.1f, 0.5f, 1.5000001f);
}
