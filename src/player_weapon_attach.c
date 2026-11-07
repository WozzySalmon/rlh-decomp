/* player_weapon_attach 0x1384c0: puts a weapon in the player's hand: takes
 * the weapon model's joint 5 frame as its matrix (a position in the hand,
 * rotated as the original does), else a fallback grip, then attaches it to
 * the player's joint 0x433. */
#include "player.h"

void player_weapon_attach(Player *p, Weapon *weapon)
{
    float m[16] __attribute__((aligned(16)));
    void *frame = anim_find_frame_by_id(weapon->actor.anim, 5);

    if (frame) {
        matrix_copy_rows(frame, m);
        weapon->actor.right.x = m[0];
        weapon->actor.right.y = m[1];
        weapon->actor.right.z = m[2];
        weapon->actor.body_pos.x = m[4];
        weapon->actor.body_pos.y = m[5];
        weapon->actor.flags |= ACTOR_MOVED;
        weapon->actor.body_pos.z = m[6];
        weapon->actor.forward.x = m[8];
        weapon->actor.forward.y = m[9];
        weapon->actor.forward.z = m[10];
        weapon->actor.pos.x = -m[14];
        weapon->actor.pos.y = -m[12];
        weapon->actor.pos.z = -m[13];
    } else if (actor_is_weapon(weapon)) {
        int i = weapon->actor.type - WEAPON_FIRST_TYPE;
        player_weapon_grip_fallback(weapon, player_grip_table + 0x10 + i * 0x20,
                                    player_grip_table + i * 0x20);
    }
    attach_to_joint(&p->actor, &weapon->actor, 0x433);
}
