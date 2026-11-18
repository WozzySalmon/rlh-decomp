/* egg_spawner_launch 0x12de40: byte for byte the original's (match_check.py: MATCH, 2026-11-16, the message word
 * is written as a pointer store, whose alias set keeps the constant's definition out of the flag stores' schedule,
 * so the allocator gives it a2).
 * Launches an egg from an egg spawner into a launch slot (verified: disassembly; roles inferred). Makes the actor
 * the spawner's declaration (data +0x1c) describes, at the spawner's joint 2 (or its position / its attachment's),
 * with the spawner's matrix; starts clip 20 (play once), remembers it in the spawner's data (+0x24), hides it and
 * makes it uncollidable (flags 0x80000, flags2 0x10004), sends it message 0x47 with 0x12 in word 3, and stores it
 * in egg_launch_table[slot]. Returns 0 when the declaration has no actor, else 1. */
#include "egg.h"
#include "actor_update.h"
#include "actor_create.h"
#include "attach.h"

/* A matrix both 8-byte aligned sides copy with ld/sd (inferred from the original's copy). */
typedef struct { long align8[0]; RwMatrix m; } AlignedMatrix;

int egg_spawner_launch(Actor *spawner, int slot)
{
    char *d = ACTOR_DATA(spawner);
    Actor *proto;
    Actor *egg;
    RwV3d pos;
    AlignedMatrix mat;
    int message[8];
    void *frame;
    RwV3d *p;
    unsigned int flags, flags2;
    AlignedMatrix *src;

    proto = actor_by_decl_index(*(int *)(d + 0x1c));
    if (proto == 0)
        return 0;
    frame = anim_find_frame_by_id(spawner->anim, 2);
    if (frame) {
        frame_world_position(frame, &pos);
    } else {
        if (spawner->attach)
            p = actor_target_position(spawner->attach);
        else
            p = &spawner->pos;
        pos.x = p->x;
        pos.y = p->y;
        pos.z = p->z;
    }
    if (spawner->attach)
        src = (AlignedMatrix *)path_point_position(spawner->attach);
    else
        src = (AlignedMatrix *)&spawner->right;
    mat = *src;
    egg = actor_create(proto->kind, 0, &pos, &mat.m, ACTOR_DATA(proto), 0, 0);
    actor_start_clip(egg, 20, 1);
    actor_anim_tick(egg);
    flags = egg->flags | 0x80000;
    flags2 = egg->flags2 | 0x10004;
    *(Actor **)(d + 0x24) = egg;
    egg->flags2 = flags2;
    egg->flags = flags;
    /* Written as a pointer store, as the original's schedule shows: an int store shares the alias set of the two
     * flag stores, which lets the scheduler put the constant's definition between them, and the allocator then
     * keeps it in v0; with the pointer type's own alias set the definition stays before both flag stores, and the
     * constant lands in a2 as the original has it (verified: the compiler's local-alloc dump, 118 in 6). */
    *(void **)&message[3] = (void *)18;
    actor_send_message(egg, 0, MSG_CHANGE_STATE, (int)message, 0);
    egg_launch_table[slot] = egg;
    return 1;
}
