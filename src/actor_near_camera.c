/* actor_near_camera 0x18e388: byte for byte the original's (match_check.py: MATCH, 2026-11-20, the VU0 distance
 * fills two u_long128 blocks through float pointers, leaving $2 out of the asm clobbers).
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

/* The VU0 distance as scriptent_update_common inlines it (inferred): two u_long128 blocks, filled through one
 * float pointer to the first with the second point at p[4]. The asm writes $2 (cfc2) without naming it as
 * clobbered, as the original's evidently did, so the compiler gives the first block's pointer v0. */
static __inline__ float near_camera_distance(RwV3d *a, RwV3d *b)
{
    u_long128 vb, va;
    float *p, *q;
    float r;

    p = (float *)&va;
    q = (float *)&vb;
    p[0] = a->x; p[1] = a->y; p[2] = a->z;
    p[4] = b->x; p[5] = b->y; p[6] = b->z;
    __asm__ __volatile__(
        "lqc2 $vf4, 0(%1)\n\t"
        "lqc2 $vf5, 0(%2)\n\t"
        "vsub.xyz $vf5, $vf5, $vf4\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vsqrt Q, $vf4x\n\t"
        "vwaitq\n\t"
        "cfc2 $2, $vi22\n\t"
        "mtc1 $2, %0"
        : "=f"(r) : "r"(p), "r"(q) : "memory");
    return r;
}

int actor_near_camera(Actor *actor)
{
    RwV3d pos, eye, flat_pos, flat_eye;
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
    dist = near_camera_distance(&flat_pos, &flat_eye);
    if (dist < 2.0f)
        return 1;
    return 0;
}
