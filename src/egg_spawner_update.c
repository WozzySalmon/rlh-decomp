/* egg_spawner_update 0x12e220: UNCHECKED (match_check.py: NO MATCH, 20 words differ, ours 135 words, original 135; the last block's float registers (the original scales dir.x in $f5 with 3.0 in $f6, ours in $f2 with $f5) and the two stack reloads of start.z and dir.z ours makes for the last add).
 * Egg spawner state machine (verified: disassembly; roles inferred). The first registered spawner runs
 * egg_spawner_manager each update. State 2 waits for the spawner's clip to finish, then goes to state 3. In state 3,
 * once it holds an egg (data +0x24), it throws it: the egg is sent message 0x6d with the point 3 units from the
 * egg toward the controlled actor along the floor (the flat unit direction times 3), the spawner shrinks by 1 (its
 * height, and its body's size y and step), the egg loses flags2 bits 4 and 0x10000, and the spawner goes to state 4
 * with its class flags and word +0x100 cleared. The distance is the VU0 normalise of the aim buffer (inline asm,
 * unit_vector), and the throw point is that direction scaled by 3 and added to the start point.
 * Left: the last block's float registers (the original scales dir.x in $f5 with 3.0 in $f6, ours in $f2 with 3.0 in
 * $f5) and the two stack reloads of start.z and dir.z ours makes for the last add where the original keeps them. */
#include "egg.h"
#include "gameplay.h"
#include "camera_actor.h"
#include "attach.h"
#include "body.h"

#define EGG (*(Actor **)(d + 0x24))   /* the egg it launched */

/* v must be 16-byte aligned with 16 bytes of room (lqc2 / sqc2 move all four words); as creature_fire's.
 * The address goes in a register operand: the original reaches the buffer as 0(v0), not by a stack offset. */
static inline void unit_vector(RwV3d *v)
{
    __asm__ __volatile__(
        "lqc2 $vf5, 0(%0)\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vrsqrt Q, $vf0w, $vf4x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz $vf5, $vf5, Q\n\t"
        "vnop\n\t"
        "sqc2 $vf5, 0(%0)\n\t"
        : : "r"(v) : "memory");
}

void egg_spawner_update(Actor *spawner)
{
    char *d;                             /* spawner + 0x168; set after the manager call, where the original sets s1 */
    Body *body;
    RwV3d start, dest, dir;
    float aim[4] __attribute__((aligned(16)));   /* normalised in place, then the throw point */
    RwV3d *p, *q, *ap;

    if (spawner == egg_spawner_table[0].spawner)
        egg_spawner_manager();
    d = ACTOR_DATA(spawner);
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
        /* One 16-byte aim[] for the buffer, filled through ap: the original reaches the throw point as 4(v0) and
         * 8(v0) off the address register (its first store, aim[0], is the stack offset 48(sp)). */
        ap = (RwV3d *)aim;
        ap->x = dir.x;
        ap->y = dir.y;
        ap->z = dir.z;
        unit_vector(ap);
        /* The order of these nine statements is shaping only (each component is independent): it is the one
         * whose scheduling gives the original's reloads of the aim buffer and its float registers in this block. */
        dir.y = ap->y;
        dir.x = ap->x;
        dir.y *= 3.0f;
        dir.z = ap->z;
        dir.x *= 3.0f;
        dir.z *= 3.0f;
        ap->x = start.x + dir.x;
        ap->y = start.y + dir.y;
        ap->z = start.z + dir.z;
        actor_send_message(EGG, spawner, 0x6d, (int)ap, 0);
        spawner->height -= 1.0f;
        EGG->flags2 &= ~0x10004;     /* bits 4 and 0x10000 (verified: lui 0xfffe, ori 0xfffb) */
        body = (Body *)spawner->body;
        body->size.y -= 1.0f;
        body->step -= 1.0f;
        ACTOR_STATE(spawner) = 4;
        spawner->field_100 = 0;
        spawner->class_flags = 0;
        return;
    }
}
