/* egg_spawner_update 0x12e220: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since a pin on start.y ($f2, with the other throw-block floats) gave the start loads the original's order and one empty asm tying the EGG argument's load to dy made the scheduler issue that load after dir.y's store, the original's last two swapped words).
 * Egg spawner state machine (verified: disassembly; roles inferred). The first registered spawner runs
 * egg_spawner_manager each update. State 2 waits for the spawner's clip to finish, then goes to state 3. In state 3,
 * once it holds an egg (data +0x24), it throws it: the egg is sent message 0x6d with the point 3 units from the
 * egg toward the controlled actor along the floor (the flat unit direction times 3), the spawner shrinks by 1 (its
 * height, and its body's size y and step), the egg loses flags2 bits 4 and 0x10000, and the spawner goes to state 4
 * with its class flags and word +0x100 cleared. The distance is the VU0 normalise of the aim buffer (inline asm,
 * unit_vector), and the throw point is that direction scaled by 3 and added to the start point.
 * The throw block's float registers are the original's by a pin on each piece (dx $f5, dy $f1, dz $f0, 3.0 $f6,
 * start.x $f3, start.z $f4), and one empty asm holds the EGG argument's load until dir.y is stored, which puts it
 * six words after the reload of start.y as the original has them (the scheduler would otherwise issue it first). */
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
    Actor *egg;                          /* the egg it launched, loaded where the original loads it */
    /* nudge, the throw block's registers: pins on the pieces the allocator would otherwise swap */
    register float dx asm("$f5"), dy asm("$f1"), dz asm("$f0"), k asm("$f6");
    register float sx asm("$f3"), sy asm("$f2");
    register float sz asm("$f4");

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
        k = 3.0f;
        sx = start.x;
        sy = start.y;
        sz = start.z;
        dx = ap->x;
        dir.x = dx;
        dy = ap->y;
        dir.y = dy;
        dz = ap->z * k;
        dx *= k;
        dy *= k;
        ap->x = sx + dx;
        dir.x = dx;
        dir.y = dy;
        /* nudge: this empty asm ties the EGG load below to dy, so the scheduler issues that load after dir.y's
         * store and not six words earlier, ahead of the reload of start.y (nothing crosses an empty asm). */
        asm("" : "=&r"(d) : "0"(d), "f"(dy));
        egg = EGG;
        dir.z = dz;
        aim[1] = sy + dy;
        aim[2] = sz + dz;
        actor_send_message(egg, spawner, 0x6d, (int)ap, 0);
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
