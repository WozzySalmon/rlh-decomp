/* npc_state_shoot 0x1343c8: an armed character's shooting state. Turns to
 * its target (dropping it, back to NPC_STATE_IDLE, when it is gone or hidden). Once turned: if the gun is
 * out of rounds (or its magazine used up) or the shot is not ready it plays the armed clip and goes to
 * NPC_STATE_ENGAGE; otherwise plays the shot row's clip and on its two fire frames fires a hitscan from
 * the muzzle at the target's centre (a type 0x132 gun) or messages the gun. */
#include "npc.h"
#include "weapon.h"


static __inline__ __attribute__((always_inline)) void unit_vector(RwV3d *v)
{
    float t[4] __attribute__((aligned(16)));

    t[0] = v->x; t[1] = v->y; t[2] = v->z; t[3] = 0.0f;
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
        : "+m"(t));
    v->x = t[0]; v->y = t[1]; v->z = t[2];
}

static __inline__ __attribute__((always_inline)) void fire_from_muzzle(Npc *npc, int which, RwV3d *aim)
{
    RwV3d muzzle, d, dir;

    if (!npc_muzzle_position(&npc->actor, which, &muzzle))
        return;
    d.x = aim->x - muzzle.x;
    d.y = aim->y - muzzle.y;
    d.z = aim->z - muzzle.z;
    unit_vector(&d);
    dir = d;
    muzzle.x += d.x;
    muzzle.y += d.y;
    muzzle.z += d.z;
    weapon_hitscan((Weapon *)npc->weapon, &muzzle, &dir, npc->target, 0);
}

int npc_state_shoot(Actor *actor)
{
    Npc *npc = (Npc *)actor;
    Actor *target = npc->target;
    Weapon *weapon;
    NpcShootRow *row;
    RwV3d *point;
    RwV3d centre;   /* the 0x7e reply (also the other branch's, which only discards it) */
    char reply[16];
    unsigned int frame, first = 0, second = 0;
    int ready, turned;
    NpcClipEntry *entry;

    point = target->attach ? actor_target_position(target->attach) : &target->pos;
    turned = actor_turn_toward_point(actor, point, 0);
    if (!target || (target->flags & 0xc) || (target->flags2 & 1)) {
        npc->target = 0;
        npc->state = NPC_STATE_IDLE;
    }
    if (!turned)
        return 0;
    weapon = (Weapon *)npc->weapon;     /* open: the original also tests weapon + 0x168 against 0 */
    actor_clip_frame(actor);
    row = npc->shoot_row;
    if (!row) {
        ready = 1;
    } else {
        ready = 0;
        first = row->frames & 0xff;
        second = (row->frames >> 8) & 0xff;
        if (weapon->mode_flags & 8) {
            if (weapon->burst_limit > 0) {
                if (weapon->field_238 < weapon->burst_limit)
                    ready = weapon->wait <= 0.0f;
            } else {
                ready = weapon->wait <= 0.0f;
            }
        } else {
            ready = weapon->wait <= 0.0f;
        }
    }
    if (!ready) {
        entry = npc_type_clip_entry(actor->type, npc_armed_clip_table, actor->anim->group, 1);
        if (entry)
            actor_start_clip(actor, entry->clip, 0x41);
        npc->state = NPC_STATE_ENGAGE;
        weapon->field_238 = 0;
        return 0;
    }
    if (!row) {
        npc->target = 0;
        npc->state = NPC_STATE_IDLE;
        return 0;
    }
    if (actor->anim->clip != row->clip)
        actor_start_clip(actor, row->clip, 0x12);
    frame = actor_clip_frame(actor);
    if (frame == first || frame == second) {
        if (weapon->kind == 0x132) {
            actor_send_message(target, actor, MSG_AIM_POINT, (int)&centre, reply);
            if (frame == first && npc->weapon)
                fire_from_muzzle(npc, 0, &centre);
            if (frame == second && npc->weapon)
                fire_from_muzzle(npc, 1, &centre);
        } else {
            RwV3d *wp;

            actor_send_message(npc->weapon, actor, MSG_AIM_POINT, (int)&centre, 0);
            wp = npc->weapon->attach ? actor_target_position(npc->weapon->attach) : &npc->weapon->pos;
            centre = *wp;
            actor_send_message(npc->weapon, actor, MSG_START, (int)target, 0);
        }
    }
    if (actor_clip_done(actor)) {
        entry = npc_type_clip_entry(actor->type, npc_armed_clip_table, actor->anim->group, 1);
        if (entry)
            actor_start_clip(actor, entry->clip, 0x41);
        npc->state = NPC_STATE_ENGAGE;
    }
    return 0;
}
