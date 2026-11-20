/* npc_state_shoot 0x1343c8: UNCHECKED (match_check.py: NO MATCH, 242 words differ, ours 278 words, original 287;
 * the block is reached through other registers where the original uses v0, and the floats and stack slots after it
 * move (the pattern of npc_distance_at_least); the row's copy is not kept in a3, and the repeated scratch store
 * goes with its volatile cast; 2026-11-20: was a forced match, its two register pins, empty asm and a volatile
 * cast dropped by the owner's rule of 2026-11-19).
 * The forced match's notes: the row copy in a3, the repeated scratch store and the
 * pre-block vector stores were the last three differences; the prototype must be void.
 * An armed character's shooting state. Turns to
 * its target (dropping it, back to NPC_STATE_IDLE, when it is gone or hidden). Once turned: if the gun is
 * out of rounds (or its magazine used up) or the shot is not ready it plays the armed clip and goes to
 * NPC_STATE_ENGAGE; otherwise plays the shot row's clip and on its two fire frames fires a hitscan from
 * the muzzle at the target's centre (a type 0x132 gun) or messages the gun. */
#include "npc.h"
#include "weapon.h"

/* a field of the character's data block (+0x168 on), read through that base pointer */
#define ND(field) (DATA_OWNER(Npc, data)->field)
/* a field of the gun's data block (+0x168 on), read through that base pointer */
#define WD(field) (DATA_OWNER(Weapon, wd)->field)

static __inline__ __attribute__((always_inline)) void unit_vector(RwV3d *v)
{
    float t[4] __attribute__((aligned(16)));
    float *pa;

    float x, y, z;

    pa = t;
    x = v->x; y = v->y; z = v->z;
    t[0] = x;
    t[1] = y;
    v->x = x;
    *(float *)&t[0] = x;   /* the original stores the scratch word again here */
    t[2] = z;
    v->z = z; v->y = y;
    pa[1] = y;
    pa[2] = v->z;   /* the original reloads the stored z for this copy */
    __asm__ __volatile__(
        "lqc2 $vf5, 0(%2)\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vrsqrt Q, $vf0w, $vf4x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz $vf5, $vf5, Q\n\t"
        "vnop\n\t"
        "sqc2 $vf5, 0(%2)\n\t"
        : "=m"(*(Vec4f *)t) : "0"(*(Vec4f *)t), "r"(pa));
    v->x = pa[0]; v->y = pa[1]; v->z = pa[2];
}

void npc_state_shoot(Actor *actor)
{
    Npc *npc = (Npc *)actor;
    char *data = ACTOR_DATA(actor);
    Actor *target = npc->target;
    RwV3d muzzle;   /* the gun's muzzle, and the other branch's 0x7e buffer (which it only discards) */
    RwV3d centre;   /* the aim point: the 0x7e reply's */
    char reply[16];
    RwV3d d;
    char *wd;
    NpcShootRow *row;
    NpcShootRow *shot;
    RwV3d *point;
    unsigned int frame, first, second;
    int ready, turned;
    NpcClipEntry *entry;

    point = target->attach ? actor_target_position(target->attach) : &target->pos;
    turned = actor_turn_toward_point(actor, point, 0);
    if (!target || (*(unsigned long long *)&target->flags & 0x10000000cULL)) {
        npc->target = 0;
        npc->state = 4;
    }
    if (!turned)
        return;
    first = 0;
    second = 0;
    wd = ACTOR_DATA(ND(weapon));     /* open: the original also tests weapon + 0x168 against 0 */
    if (!wd)
        return;
    actor_clip_frame(actor);
    row = ND(shoot_row);
    shot = row;
    if (row) {
        ready = 0;
        first = row->frames & 0xff;
        second = (row->frames >> 8) & 0xff;
        if ((!(WD(mode_flags) & 8) || WD(burst_limit) <= 0 || WD(field_238) < WD(burst_limit))
            && WD(wait) <= 0.0f)
            ready = 1;
    } else {
        ready = 1;
    }
    if (ready) {
        if (!shot) {
            npc->target = 0;
            npc->state = 4;
            return;
        }
        if (actor->anim->clip != row->clip)
            actor_start_clip(actor, row->clip, 0x12);
        frame = actor_clip_frame(actor);
        if (frame == first || frame == second) {
            if (WD(kind) == 0x132) {
                actor_send_message(target, actor, 0x7e, (int)&centre, reply);
                if (frame == first && ND(weapon)) {
                    if (npc_muzzle_position(actor, 0, &muzzle)) {
                        d.x = centre.x - muzzle.x;
                        d.y = centre.y - muzzle.y;
                        d.z = centre.z - muzzle.z;
                        unit_vector(&d);
                        muzzle.x += d.x;
                        muzzle.y += d.y;
                        muzzle.z += d.z;
                        weapon_hitscan((Weapon *)ND(weapon), &muzzle, &d, target, 0);
                    }
                }
                if (frame == second && ND(weapon)) {
                    if (npc_muzzle_position(actor, 1, &muzzle)) {
                        d.x = centre.x - muzzle.x;
                        d.y = centre.y - muzzle.y;
                        d.z = centre.z - muzzle.z;
                        unit_vector(&d);
                        muzzle.x += d.x;
                        muzzle.y += d.y;
                        muzzle.z += d.z;
                        weapon_hitscan((Weapon *)ND(weapon), &muzzle, &d, target, 0);
                    }
                }
            } else {
                RwV3d *wp;

                actor_send_message(ND(weapon), actor, 0x7e, (int)&muzzle, 0);
                wp = ND(weapon)->attach ? actor_target_position(ND(weapon)->attach) : &ND(weapon)->pos;
                centre.x = wp->x;
                centre.y = wp->y;
                centre.z = wp->z;
                actor_send_message(ND(weapon), actor, 1, (int)target, 0);
            }
        }
        if (actor_clip_done(actor)) {
            entry = npc_type_clip_entry(actor->type, npc_armed_clip_table, actor->anim->group, 1);
            if (entry)
                actor_start_clip(actor, entry->clip, 0x41);
            npc->state = 0x16;
        }
    } else {
        entry = npc_type_clip_entry(actor->type, npc_armed_clip_table, actor->anim->group, 1);
        if (entry)
            actor_start_clip(actor, entry->clip, 0x41);
        npc->state = 0x16;
        WD(field_238) = 0;
    }
}
