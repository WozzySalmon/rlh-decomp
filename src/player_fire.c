/* player_fire 0x13d158: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the player's and
 * the weapon's data blocks (+0x168) go through their own base pointers (s1, s3), the shooting test is written
 * positive with the fire code as its then-arm, the segment vectors are 16 bytes each (the second at sp+0x10) and
 * written component by component, one load of the weapon's height fills both seg[1].y and seg[0].y through a named
 * temp, and the weapon pointer is read before the flags test (which puts the base in the prologue and the load in
 * the bne's delay slot)).
 * The fire action: shoots with a shooting weapon (once the aim clip is past its loop frame), enters the scope view
 * for a scoped one, else ends the scope view. */
#include "player.h"
#include "collision.h"

/* The player's and the weapon's own words (+0x168 on) are read through a base pointer: the original keeps
 * p + 0x168 in s1 and the weapon's in s3, and reads weapon (+0x74), weapon_type (+0x6c), armed (+0xa0) and
 * upper_request (+0xa4) off it, and the weapon's mode_flags (+0x1c) and fire_range (+0x4c). */
#define PF(field) (*(typeof(((Player *)0)->field) *)(base + ((int)&((Player *)0)->field - 0x168)))
#define WF(field) (*(typeof(((Weapon *)0)->field) *)(wbase + ((int)&((Weapon *)0)->field - 0x168)))

int player_fire(Player *p, int a1)
{
    char *base = ACTOR_DATA(&p->actor);
    Weapon *weapon = PF(weapon);          /* read first: the original loads it before the flags test */
    AnimState *anim;
    char *wbase;
    PaddedV3 seg[2];                     /* 16-byte vectors: the original's second one is at sp+0x10 */
    RwV3d *pos;
    float range, height;

    if (p->actor.flags & 0x200000)
        return 0;
    if (weapon && actor_is_weapon(weapon)) {
        anim = p->actor.anim;
        if (anim->upper_clip == weapon_rows[PF(weapon_type) - WEAPON_FIRST_TYPE].aim_clip
            && anim->upper_frame < ((ClipRecord *)anim->upper_record)->loop_frame)
            return 0;
        wbase = ACTOR_DATA(weapon);
        if (WF(mode_flags) & WEAPON_MODE_SHOOTS) {
            if (p->health > 0 && PF(armed) && PF(upper_request) == 0 && p->state != PLAYER_LADDER_STATE) {
                pos = p->actor.attach ? actor_target_position(p->actor.attach) : &p->actor.pos;
                seg[0].v.x = pos->x;
                seg[0].v.y = pos->y;
                seg[0].v.z = pos->z;
                pos = weapon->actor.attach ? actor_target_position(weapon->actor.attach) : &weapon->actor.pos;
                seg[1].v.x = pos->x;
                height = pos->y;
                seg[1].v.y = height;
                seg[1].v.z = pos->z;
                seg[0].v.y = height;      /* the original overwrites seg[0].y with the weapon's height too */
                range = 30.0f;
                if (WF(fire_range) > 0.0f)
                    range = WF(fire_range);
                return player_fire_shot(p, a1, &seg[0].v, range);
            }
        } else if (guided_projectile) {
            return player_scope_camera(90.0f, guided_projectile, a1);
        }
    }
    player_scope_camera_end();
    return 0;
}
