/* player_weapon_attach 0x1384c0: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the three
 * axis copies are one inline helper (to the actor's right, up and forward, then the negated position), the matrix
 * is a RwMatrix local, the temporaries are declared negated before moved, and the up and forward source rows go
 * through pins in a2 and a3).
 * Puts a weapon in the player's hand: takes
 * the weapon model's joint 5 frame as its matrix (a position in the hand,
 * rotated as the original does), else a fallback grip, then attaches it to
 * the player's joint 0x433. */
#include "player.h"

static __inline__ void weapon_axis_copy(RwV3d *to, float *from)
{
    to->x = from[0];
    to->y = from[1];
    to->z = from[2];
}

void player_weapon_attach(Player *p, Weapon *weapon)
{
    RwMatrix m __attribute__((aligned(16)));
    RwV3d negated;
    RwV3d moved;
    /* nudge: the original reaches the up and forward rows through registers a2 and a3, not folded into stack offsets; no call between the set and the use */
    register float *up_row asm("$6");
    register float *forward_row asm("$7");
    void *frame = anim_find_frame_by_id(weapon->actor.anim, 5);

    if (frame) {
        matrix_copy_rows(frame, (float *)&m);
        weapon_axis_copy(&weapon->actor.right, &m.right.x);
        up_row = &m.up.x;
        forward_row = &m.at.x;
        weapon_axis_copy(&weapon->actor.up, up_row);
        weapon->actor.flags |= ACTOR_MOVED;
        weapon_axis_copy(&weapon->actor.forward, forward_row);
        moved.x = m.pos.z; moved.y = m.pos.x; moved.z = m.pos.y;
        negated.x = -moved.x; negated.y = -moved.y; negated.z = -moved.z;
        weapon_axis_copy(&weapon->actor.pos, &negated.x);
    } else if (actor_is_weapon(weapon)) {
        int i = weapon->actor.type - WEAPON_FIRST_TYPE;
        player_weapon_grip_fallback(weapon, player_grip_table + 0x10 + i * 0x20,
                                    player_grip_table + i * 0x20);
    }
    attach_to_joint(&p->actor, &weapon->actor, 0x433);
}
