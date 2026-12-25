/* npc_state_shoot 0x1343c8: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since the aim goes
 * through an inline direction helper and maths.h's inline VU0 normalise with its volatile scratch buffer, and the
 * row test after the wait check reads a 64-bit copy of the row pointer).
 * An armed character's shooting state. Turns to
 * its target (dropping it, back to NPC_STATE_IDLE, when it is gone or hidden). Once turned: if the gun is
 * out of rounds (or its magazine used up) or the shot is not ready it plays the armed clip and goes to
 * NPC_STATE_ENGAGE; otherwise plays the shot row's clip and on its two fire frames fires a hitscan from
 * the muzzle at the target's centre (a type 0x132 gun) or messages the gun. */
#include "npc.h"
#include "weapon.h"
#include "maths.h"

/* a field of the character's data block (+0x168 on), read through that base pointer */
#define ND(field) (DATA_OWNER(Npc, data)->field)
/* a field of the gun's data block (+0x168 on), read through that base pointer */
#define WD(field) (DATA_OWNER(Weapon, wd)->field)

static __inline__ void copy_vec3(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void sub_vec3(RwV3d *dst, RwV3d *a, RwV3d *b)
{
    dst->x = a->x - b->x;
    dst->y = a->y - b->y;
    dst->z = a->z - b->z;
}

/* o = b - a, worked out in a vector of its own. */
static __inline__ void direction_to(RwV3d *o, RwV3d *a, RwV3d *b)
{
    RwV3d d;

    sub_vec3(&d, b, a);
    copy_vec3(o, &d);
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
    long shot;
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
    shot = (long)(int)row;
    if (row) {
        ready = 0;
        first = row->frames & 0xff;
        second = (row->frames >> 8) & 0xff;
        if ((!(WD(mode_flags) & 8) || WD(burst_limit) <= 0 || WD(burst_shots) < WD(burst_limit))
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
                        direction_to(&d, &muzzle, &centre);
                        vec3_normalize_inline(&d);
                        muzzle.x += d.x;
                        muzzle.y += d.y;
                        muzzle.z += d.z;
                        weapon_hitscan((Weapon *)ND(weapon), &muzzle, &d, target, 0);
                    }
                }
                if (frame == second && ND(weapon)) {
                    if (npc_muzzle_position(actor, 1, &muzzle)) {
                        direction_to(&d, &muzzle, &centre);
                        vec3_normalize_inline(&d);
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
        WD(burst_shots) = 0;
    }
}
