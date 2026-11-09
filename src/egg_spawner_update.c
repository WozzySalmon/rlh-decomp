/* egg_spawner_update 0x12e220: UNCHECKED (match_check.py: NO MATCH, 101 words differ, ours 131 words, original 135; the original reaches its VU0 normalise buffer through a pointer register (addiu v0,sp,48; lqc2 0(v0)) that is also the message argument, and holds the second position pointer in v1; ours addresses the buffer by its stack offset and so differs from the second position onward)
 * Egg spawner state machine (verified: disassembly; roles inferred). The first registered spawner runs
 * egg_spawner_manager each update. State 2 waits for the spawner's clip to finish, then goes to state 3. In state 3,
 * once it holds an egg (data +0x24), it throws it: the egg is sent message 0x6d with the point 3 units from the
 * egg toward the controlled actor along the floor (the flat unit direction times 3), the spawner shrinks by 1 (its
 * height, and its body's size y and step), the egg loses flags2 bit 4, and the spawner goes to state 4 with its
 * class flags and word +0x100 cleared. */
#include "egg.h"
#include "gameplay.h"
#include "camera_actor.h"
#include "attach.h"
#include "body.h"

#define EGG (*(Actor **)(d + 0x24))   /* the egg it launched */

/* v must be 16-byte aligned with 16 bytes of room (lqc2 / sqc2 move all four words); as creature_fire's. */
static inline void unit_vector(RwV3d *v)
{
    __asm__ __volatile__(
        "lqc2 $vf5, %0\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vrsqrt Q, $vf0w, $vf4x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz $vf5, $vf5, Q\n\t"
        "vnop\n\t"
        "sqc2 $vf5, %0\n\t"
        : "+m"(*(float (*)[4])v));
}

void egg_spawner_update(Actor *spawner)
{
    char *d = (char *)spawner + 0x168;
    Body *body;
    RwV3d start, dest, dir;
    struct { RwV3d v; float pad; } aim __attribute__((aligned(16)));   /* normalised in place, then the throw point */
    RwV3d *p, *q;

    if (spawner == egg_spawner_table[0].spawner)
        egg_spawner_manager();
    switch ((unsigned int)ACTOR_STATE(spawner)) {
    case 1:
        return;
    case 2:
        if (actor_clip_done(spawner))
            ACTOR_STATE(spawner) = 3;
        return;
    case 3:
        if (EGG == 0)
            return;
        if (EGG->attach)
            p = actor_target_position(EGG->attach);
        else
            p = &EGG->pos;
        start.x = p->x;
        start.y = p->y;
        start.z = p->z;
        if (controlled_actor->attach)
            q = actor_target_position(controlled_actor->attach);
        else
            q = &controlled_actor->pos;
        dest.x = q->x;
        dest.y = q->y;
        dest.z = q->z;
        dir.x = dest.x - start.x;
        dir.y = 0;
        dir.z = dest.z - start.z;
        aim.v.x = dir.x;
        aim.v.y = dir.y;
        aim.v.z = dir.z;
        unit_vector(&aim.v);
        dir.x = aim.v.x;
        dir.y = aim.v.y;
        dir.z = aim.v.z;
        dir.x *= 3.0f;
        dir.y *= 3.0f;
        dir.z *= 3.0f;
        aim.v.x = start.x + dir.x;
        aim.v.y = start.y + dir.y;
        aim.v.z = start.z + dir.z;
        actor_send_message(EGG, spawner, 0x6d, (int)&aim, 0);
        spawner->height -= 1.0f;
        EGG->flags2 &= 0xfffffffb;
        body = (Body *)spawner->body;
        body->size.y -= 1.0f;
        body->step -= 1.0f;
        ACTOR_STATE(spawner) = 4;
        spawner->class_flags = 0;
        spawner->field_100 = 0;
        return;
    }
}
