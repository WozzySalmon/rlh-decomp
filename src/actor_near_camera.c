/* actor_near_camera 0x18e388: byte for byte the original's (match_check.py: MATCH, 2026-11-21, in plain C: the VU0
 * distance is written out with maths.h's VU0_DISTANCE_T8 on an aligned float[8] among the locals, every write in
 * bounds; before, it wrote the second point past the end of a 16-byte block).
 * Whether the blended draw pass should take this actor (inferred from
 * actor_draw_pass, whose pass 0 marks the actors it accepts): 0 while a scope or missile view is up, for a set of
 * kinds and NPC types that are never blended, for a kind 0x15 actor whose record's +0x30 word is 0, for a short
 * actor (height under 0.75) that is over 2.0 below the camera eye, and while cinematic mode is on; otherwise 0
 * until the script's ChangeCameraTransparentState action has left the camera's near_actors_solid word 0, then
 * 1 when the actor's horizontal distance to the camera eye is under 2.0. The two heights are taken from the
 * actor's attached target when it has one, else from its own position (verified: the attach test and
 * actor_target_position's call). */
#include "actor.h"
#include "actor_kind.h"
#include "attach.h"
#include "camera.h"
#include "camera_actor.h"
#include "maths.h"
#include "player.h"
#include "script_actions.h"
#include "sound.h"
#include "weapon.h"


int actor_near_camera(Actor *actor)
{
    RwV3d pos, eye, flat_pos, flat_eye;
    float t[8] __attribute__((aligned(16)));
    RwV3d *target;
    Camera *cam;
    float dist;

    if (player_scope_pending_end)
        return 0;
    if (scope_view_active)
        return 0;
    if (actor->kind == KIND_PLAYER || actor->kind == KIND_MUZZLE_FLASH
        || actor->type == 12 || actor->type == 13 || actor->type == 14
        || actor->kind == KIND_AMMO_CARTRIDGE || actor->kind == KIND_PLATFORM || actor->kind == KIND_BIOGROWTH
        || actor->kind == KIND_DOOR || actor->kind == KIND_WATER)
        return 0;
    /* the kind 0x15 record's +0x30 word (the invisible door's panel height): 0 means nothing to blend */
    if (actor->kind == KIND_PROP && ACTOR_FIELD(actor, int, 0x198) == 0)
        return 0;
    if (actor->height < 0.75f) {
        int below;
        RwV3d *low_target;

        low_target = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
        camera_eye_position(&pos, &game_camera);
        below = low_target->y < pos.y - 2.0f;
        if (below)
            return 0;
    }
    /* the script's ChangeCameraTransparentState action sets near_actors_solid (0x34212c = the camera's +0xcc) and
     * the pass is off while it is set */
    if (cinematic_mode_get())
        return 0;
    cam = &game_camera;
    if (cam->near_actors_solid != 0)
        return 0;
    target = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    pos.x = target->x;
    pos.y = target->y;
    pos.z = target->z;
    camera_eye_position(&eye, &game_camera);
    pos.y = eye.y = 0.0f;
    /* the copies are what the original's words do: two block copies of the flattened vectors (dead stores GCC
     * can't drop, since it keeps the vectors in memory for vu0_distance) */
    flat_pos.x = pos.x;
    flat_pos.y = pos.y;
    flat_pos.z = pos.z;
    flat_eye.x = eye.x;
    flat_eye.y = eye.y;
    flat_eye.z = eye.z;
    VU0_DISTANCE_T8(dist, t, flat_pos, flat_eye);
    if (dist < 2.0f)
        return 1;
    return 0;
}
