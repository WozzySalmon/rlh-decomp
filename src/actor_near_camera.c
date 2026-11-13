/* actor_near_camera 0x18e388: whether the blended draw pass should take this actor (inferred from
 * actor_draw_pass, whose pass 0 marks the actors it accepts): 0 while a scope or missile view is up, for a set of
 * kinds and NPC types that are never blended, for a kind 0x15 actor whose record's +0x30 word is 0, for a short
 * actor (height under 0.75) that is over 2.0 below the camera eye, and while cinematic mode is on; otherwise 0
 * until the script's camera-transparency action has left the camera's +0xcc word 0, then 1 when the actor's
 * horizontal distance to the camera eye is under 2.0. The two heights are taken from the actor's attached target
 * when it has one, else from its own position (verified: the attach test and actor_target_position's call). */
#include "actor.h"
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
    RwV3d *target;
    float dist;

    if (player_scope_pending_end)
        return 0;
    if (scope_view_active)
        return 0;
    if (actor->kind == 5 || actor->kind == 26
        || actor->type == 12 || actor->type == 13 || actor->type == 14
        || actor->kind == 27 || actor->kind == 63 || actor->kind == 48
        || actor->kind == 9 || actor->kind == 24)
        return 0;
    /* the kind 0x15 record's +0x30 word (the invisible door's panel height): 0 means nothing to blend */
    if (actor->kind == 21 && ACTOR_FIELD(actor, int, 0x198) == 0)
        return 0;
    if (actor->height < 0.75f) {
        int below;

        target = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
        camera_eye_position(&pos, &game_camera);
        below = target->y < pos.y - 2.0f;
        if (below)
            return 0;
    }
    /* the script's camera-transparency action (0x34212c = the camera's +0xcc) turns the pass off when it is set */
    if (cinematic_mode_get())
        return 0;
    if (*(int *)&game_camera.unknown_cc[0] != 0)
        return 0;
    target = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    pos.x = target->x;
    pos.y = target->y;
    pos.z = target->z;
    camera_eye_position(&eye, &game_camera);
    pos.y = 0.0f;
    eye.y = 0.0f;
    /* the copies are what the original's words do: two block copies of the flattened vectors (dead stores GCC
     * can't drop, since it keeps the vectors in memory for vu0_distance) */
    flat_pos.x = pos.x;
    flat_pos.y = pos.y;
    flat_pos.z = pos.z;
    flat_eye.x = eye.x;
    flat_eye.y = eye.y;
    flat_eye.z = eye.z;
    dist = vu0_distance(&flat_pos, &flat_eye);
    if (dist < 2.0f)
        return 1;
    return 0;
}
