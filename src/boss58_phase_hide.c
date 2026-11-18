/* boss58_phase_hide 0x109b60: byte for byte the original's (match_check.py: MATCH, 2026-11-17, the case-3 rows go
 * through file-local inline copy helpers with x/y registers pinned where the original loads them, and one tied
 * memory output on dir.x with a $17 clobber places the unit base and the dir reload in the original slots).
 * Boss 0x58's hide phase (the port's note, inferred). Each update the first timer (boss58_point_x) falls and the
 * second (boss58_point_y) rises by 1/30. When the first is under 0 the boss
 * leaves its phase: in CREATURE_STATE_BOSS58_RETREAT it goes idle (sub-phase
 * 5, with a new 7 to 9 timer, CREATURE_STATE_IDLE) or starts clip 11 (new 1
 * to 2 timer, sub-phase 5); in any state but CREATURE_STATE_MELEE it calls
 * boss58_enter_retreat. Outside the retreat state it returns 0.
 * Otherwise it works from the ground-plane direction to the player and its own forward axis, through the sub-phase
 * in the data word at +0x258: 0 turns to the player and starts clip 112 (clears the second timer), 1 waits for the
 * clip and starts clip 95, 2 moves along the forward axis at the armour's speed scaled by boss58_phase_value until
 * the player is behind it (then 3), 3 turns toward the player (15 x forward + direction, normalised, the boss's
 * three axes rebuilt) and moves at 0.8 of that speed until it faces the player
 * (dot above 0.995) or the player's MSG_IS_DOWN reply is non-zero (then 2; verified: the bne at +0x5d4 goes
 * straight to the store). Last, with the blend
 * value over 1e-6 and the player within 2.5, it hits the player (messages 10 twice: {3, 12, 0}, then damage 80 x
 * the gun damage scale + 0.5) and keeps the first timer at 4 or more; returns 1.

The sub-phase is a six-entry jump table (0x3f57b0): 0 to 3 are the bodies above and 4 and 5 go to the same place as the default (verified: the table's words read out of the executable). The phase word and the gun damage scale are reached off the +0x168 data block pointer, as the original does (verified). The three axis-row copies go through file-local inlined helpers; the first row's x and the other rows' x/y load registers are pinned so their loads and stores land as the original's (nudge). Claims about what the numbers mean are inferred; the arithmetic, branches, calls and stores are verified against the disassembly. */
#include "creature_update.h"
#include "rand.h"
#include "player.h"

/* The distance from *a to *b on VU0; the transfer register is tied to the first pointer,
 * as in actor_follow_step, so the first row's base can stay in v0. */
static __inline__ float hide_vu0_distance(RwV3d *a, RwV3d *b)
{
    float r;
    int t;
    __asm__ __volatile__(
        "lqc2 $vf4, 0(%1)\n\t"
        "lqc2 $vf5, 0(%3)\n\t"
        "vsub.xyz $vf5, $vf5, $vf4\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vsqrt Q, $vf4x\n\t"
        "vwaitq\n\t"
        "cfc2 %1, $vi22\n\t"
        "mtc1 %1, %0"
        : "=f"(r), "=r"(t) : "1"(a), "r"(b) : "memory");
    return r;
}

/* One matrix row copied member by member, as the original's three row blocks. */
static __inline__ void hide_copy_row_first(RwV3d *dst, RwV3d *src)
{
    register float a asm("$f1");  /* nudge: the first row's x loads into f1 */
    a = src->x; dst->x = a;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void hide_copy_row(RwV3d *dst, RwV3d *src)
{
    register float a asm("$f1"), b asm("$f2");  /* nudge: the other rows' x/y registers */
    a = src->x; dst->x = a;
    b = src->y; dst->y = b;
    dst->z = src->z;
}

OWN(0x40f590, float boss58_point_x);
OWN(0x40f594, float boss58_point_y);

int boss58_phase_hide(Creature *creature)
{
    RwV3d c_pos __attribute__((aligned(16)));
    register float fx asm("$f1");  /* nudge: the original copies the forward axis through f1 */
    RwV3d player_pos;
    RwV3d dir;
    RwV3d forward;
    RwV3d unit __attribute__((aligned(16)));
    RwV3d turn __attribute__((aligned(16)));
    RwMatrix m;
    int reply;
    int reply2;
    RwV3d *u;
    RwV3d *tp;
    register RwV3d *rbase asm("$2"), *ubase asm("$3");  /* nudge: the hit block's two matrix rows */
    RwV3d *p;
    RwV3d *last;
    RwV3d *up_row;
    RwV3d *fwd_row;
    char *data = ACTOR_DATA(creature);   /* the creature's data block, as the original works from it */
    float value;

    boss58_point_x = boss58_point_x - 1.0f / 30.0f;
    boss58_point_y = boss58_point_y + 1.0f / 30.0f;
    if (boss58_point_x < 0.0f) {
        if (creature->state == CREATURE_STATE_BOSS58_RETREAT) {
            if (*(int *)(data + 0xf0) == 5) {
                actor_start_idle((Actor *)creature);
                boss58_point_x = rand_float_range(7.0f, 9.0f);
                creature->state = CREATURE_STATE_IDLE;
                creature->flags2 &= ~4;
                creature->flags &= 0x7fffffff;
                ((Actor *)creature)->field_c4 = 0;
            } else {
                actor_start_clip((Actor *)creature, 11, 17);
                boss58_point_x = rand_float_range(1.0f, 2.0f);
                *(int *)(data + 0xf0) = 5;
                creature->flags2 &= ~4;
                creature->flags &= 0x7fffffff;
                ((Actor *)creature)->field_c4 = 0;
            }
        } else if (creature->state != CREATURE_STATE_MELEE) {
            boss58_enter_retreat(creature);
        }
    }
    if (creature->state != CREATURE_STATE_BOSS58_RETREAT)
        return 0;
    p = creature->attach ? actor_target_position(creature->attach) : &creature->pos;
    c_pos.x = p->x; c_pos.y = p->y; c_pos.z = p->z;
    p = controlled_actor->attach ? actor_target_position(controlled_actor->attach) : &controlled_actor->pos;
    player_pos.x = p->x; player_pos.y = p->y; player_pos.z = p->z;
    dir.x = player_pos.x - c_pos.x;
    dir.y = 0.0f;
    dir.z = player_pos.z - c_pos.z;
    if (creature->attach) {
        p = (RwV3d *)((char *)path_point_position(creature->attach) + 32);
        fx = p->x;
    } else {
        p = &((Actor *)creature)->forward;
        fx = p->x;
    }
    forward.x = fx;
    {
        register float q0 asm("$f0"), q1 asm("$f1");  /* nudge: the original reuses f0/f1 across both copies */
        q0 = p->y; forward.y = q0;
        q1 = p->z; forward.z = q1;
        asm volatile("" : "=m"(dir.x) : "0"(dir.x), "f"(q1) : "$17");  /* nudge: hold the dir.x load after the p.z store and the unit base after it */
        u = &unit;                      /* the pointer form here: the original's unit copy reads back through it */
        q0 = dir.x; u->x = q0;
        q1 = dir.y; u->y = q1;
        q0 = dir.z; u->z = q0;
    }
    boss_vu0_normalize_in_place(u);
    dir.x = u->x; dir.y = u->y; dir.z = u->z;
    actor_send_message(controlled_actor, (Actor *)creature, MSG_IS_DOWN, (int)&reply, 0);
    value = 0.0f;
    switch (*(int *)(data + 0xf0)) {
    case 0:
        if (actor_turn_toward_point((Actor *)creature, &player_pos, 0)) {
            actor_start_clip((Actor *)creature, 112, 18);
            *(int *)(data + 0xf0) = 1;
            boss58_point_y = 0.0f;
        }
        break;
    case 1:
        if (actor_clip_done((Actor *)creature)) {
            actor_start_clip((Actor *)creature, 95, 1);
            *(int *)(data + 0xf0) = 2;
        }
        break;
    case 2:
        value = boss58_phase_value();
        {
            float speed = creature->armor->field_08 * value;
            float sx = speed * forward.x;
            float sy = speed * forward.y;
            float sz = speed * forward.z;
            unit.x = sx; unit.y = sy; unit.z = sz;
            c_pos.x = c_pos.x + sx; c_pos.y = c_pos.y + sy; c_pos.z = c_pos.z + sz;
        }
        {
            register RwV3d *q asm("$3");   /* nudge: the original keeps this pointer in v1 */
            RwV3d *lp;  /* the case-2 last_pos base */
            register float rx asm("$f1");  /* nudge: the original loads the first source component into f1 */
            if (creature->attach) { p = actor_target_position(creature->attach); q = p; }
            else q = &creature->pos;
            lp = &((Actor *)creature)->last_pos;
            rx = q->x; ((Actor *)creature)->last_pos.x = rx; lp->y = q->y; lp->z = q->z;
        }
        actor_set_body_position((Actor *)creature, &c_pos);
        creature->flags2 |= 0x40000;
        if (reply == 0) {
            if (dir.x * forward.x + dir.y * forward.y + dir.z * forward.z < 0.0f)
                *(int *)(data + 0xf0) = 3;
        }
        break;
    case 3:
        value = boss58_phase_value();
        {
            register float f15 asm("$f1");  /* nudge: the original's scale is f1 */
            register float tx asm("$f2"), ty asm("$f3"), tz asm("$f6");  /* nudge: the original's product registers */
            register float dx asm("$f4"), dy asm("$f5"), dz asm("$f0");  /* nudge: the original's direction registers */
            tp = &turn;
            f15 = 15.0f;
            tx = forward.x * f15; ty = forward.y * f15; tz = forward.z * f15;
            dx = dir.x; dy = dir.y; dz = dir.z;
            *(volatile float *)&turn.x = tx; *(volatile float *)&turn.y = ty; *(volatile float *)&turn.z = tz;
            dx = tx + dx; dy = ty + dy; dz = tz + dz;
            unit.x = dx; unit.y = dy; unit.z = dz;
            turn.x = unit.x;
            asm("" : "=m"(turn.x) : "0"(turn.x));  /* nudge: raise the sum-x store above the product-z store */
            tp->y = dy; tp->z = *(volatile float *)&unit.z;
        }
        boss_vu0_normalize_in_place(&turn);
        {
            register float q0 asm("$f1"), q1 asm("$f0");
            q0 = turn.x; unit.x = q0;
            q1 = tp->y; unit.y = q1;
            q0 = tp->z; unit.z = q0;
        }
        matrix_from_direction(&m, &unit);
        {
        register ActorArmor *armor3 asm("$5");  /* nudge: the original keeps the armour pointer in a1 */
        register void *attach3 asm("$6");  /* nudge: the original keeps the attach pointer in a2 */
        armor3 = creature->armor;
        attach3 = creature->attach;
        last = &creature->back_axis;
        up_row = &((Actor *)creature)->up;
        fwd_row = &((Actor *)creature)->forward;
        hide_copy_row_first(&creature->back_axis, &m.right);
        hide_copy_row(&((Actor *)creature)->up, &m.up);
        hide_copy_row(&((Actor *)creature)->forward, &m.at);
        {
            register float spd asm("$f1"), f08 asm("$f4");  /* nudge: the original's speed and 0.8 registers */
            register float ux asm("$f3"), uy asm("$f6"), uz asm("$f0");  /* nudge: the original's direction registers */
            f08 = 0.8f;
            spd = armor3->field_08 * f08;
            spd = spd * value;
            ux = unit.x; uy = unit.y; uz = unit.z;
            turn.x = spd * ux; turn.y = spd * uy; turn.z = spd * uz;
        }
        c_pos.x = c_pos.x + turn.x; c_pos.y = c_pos.y + turn.y; c_pos.z = c_pos.z + turn.z;
        {
            register RwV3d *q asm("$3");   /* nudge: the original keeps this pointer in v1 */
            RwV3d *lp;  /* the case-3 last_pos base */
            register float rx asm("$f1");  /* nudge: the original loads the first source component into f1 */
            if (attach3) { p = actor_target_position(attach3); q = p; }
            else q = &creature->pos;
            lp = &((Actor *)creature)->last_pos;
            rx = q->x; ((Actor *)creature)->last_pos.x = rx; lp->y = q->y; lp->z = q->z;
        }
        actor_set_body_position((Actor *)creature, &c_pos);
        creature->flags2 |= 0x40000;
        if (reply != 0 || dir.x * forward.x + dir.y * forward.y + dir.z * forward.z > 0.995f) {   /* 0.995: the original loads 0x3f7eb852 at 0x10a15c (verified; was 0.99) */
            asm volatile("" ::: "memory");  /* nudge: leave the branch's delay slot empty, as the original does */
            *(int *)(data + 0xf0) = 2;
        }
        }
        break;
    case 4:
    case 5:
        break;
    }
    if (value > 1e-6) {
        {
            register float cx asm("$f4"), cz asm("$f0"), px asm("$f1");
            register float cy asm("$f5"), py asm("$f2"), pz asm("$f3");
            register float r0 asm("$f1"), r1 asm("$f0");
            rbase = &m.right;
            ubase = &m.up;
            cx = c_pos.x; cz = c_pos.z; px = player_pos.x;
            cy = c_pos.y; py = player_pos.y; pz = player_pos.z;
            unit.z = cz;
            turn.x = px; turn.y = py; turn.z = pz;
            unit.x = cx; unit.y = cy;
            rbase->x = cx; rbase->y = cy;
            /* nudge: the original reloads these four values from the local vectors */
            rbase->z = *(volatile float *)&unit.z;
            asm volatile("" ::: "memory");
            r0 = *(volatile float *)&turn.x; ((RwMatrix *)rbase)->up.x = r0;
            r1 = *(volatile float *)&turn.y; ((RwMatrix *)rbase)->up.y = r1;
            r0 = *(volatile float *)&turn.z; ((RwMatrix *)rbase)->up.z = r0;
        }
        {
            register float dist asm("$f2");  /* nudge: the original compares the distance in f2 */
            dist = hide_vu0_distance(rbase, ubase);
            if (dist < 2.5f) {
            actor_send_message(controlled_actor, (Actor *)creature, MSG_IS_DOWN, (int)&reply2, 0);
            asm volatile("" ::: "$3");  /* nudge: keep v1 busy so the reply reload lands in v0 */
            if (reply2 == 0) {
                ((int *)&unit)[0] = 3;
                ((int *)&unit)[1] = 12;
                ((int *)&unit)[2] = 0;
                actor_send_message(controlled_actor, (Actor *)creature, MSG_HIT, (int)&unit, 0);
                ((int *)&unit)[0] = (int)(*(float *)(data + 0xa4) * 80.0f + 0.5f);
                ((int *)&unit)[1] = 0;
                ((int *)&unit)[2] = 0;
                actor_send_message(controlled_actor, (Actor *)creature, MSG_HIT, (int)&unit, 0);
                if (boss58_point_x < 4.0f)
                    boss58_point_x = 4.0f;
            }
            }
        }
    }
    return 1;
}
