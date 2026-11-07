/* player_fire 0x13d158: the fire action: shoots with a shooting weapon (once the aim clip is past its loop frame), enters the scope view for a scoped one, else ends the scope view. */
#include "player.h"

int player_fire(Player *p, int a1)
{
    Weapon *weapon;
    AnimState *anim;
    RwV3d seg[2], *pos;
    float range;

    if (p->actor.flags & 0x200000)
        return 0;
    weapon = p->weapon;
    if (weapon && actor_is_weapon(weapon)) {
        anim = p->actor.anim;
        if (anim->upper_clip == weapon_rows[p->weapon_type - WEAPON_FIRST_TYPE].aim_clip
            && anim->upper_frame < ((ClipRecord *)anim->upper_record)->loop_frame)
            return 0;
        if (!(weapon->mode_flags & WEAPON_MODE_SHOOTS)) {
            if (guided_projectile)
                return player_scope_camera(90.0f, guided_projectile, a1);
        } else if (p->health > 0 && p->armed && p->upper_request == 0 && p->state != PLAYER_LADDER_STATE) {
            pos = p->actor.attach ? actor_target_position(p->actor.attach) : &p->actor.pos;
            seg[0] = *pos;
            pos = weapon->actor.attach ? actor_target_position(weapon->actor.attach) : &weapon->actor.pos;
            seg[1].x = pos->x;
            seg[1].y = pos->y;
            seg[1].z = pos->z;
            seg[0].y = pos->y;
            range = 30.0f;
            if (weapon->fire_range > 0.0f)
                range = weapon->fire_range;
            return player_fire_shot(p, a1, seg, range);
        }
    }
    player_scope_camera_end();
    return 0;
}
