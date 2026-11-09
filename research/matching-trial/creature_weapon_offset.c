/* creature_weapon_offset 0x11d148: matching trial (MATCH except 4 assembler hazard nops, tolerated by mcmp.py: README "Assembler nops"; 2026-11-08). Gives the position and rotation offsets (pos, rot) of the weapon a creature holds, by the creature's type (and, for type 28, its model): zero for any other. */
#include "actor.h"

#include "rlh.h"
extern float creature_weapon_offset_z AT(0x40f680);      /* 0x40f680: a float of another file (type 48's position z) */

void creature_weapon_offset(Actor *creature, int unused, RwV3d *pos, RwV3d *rot)
{
    pos->x = pos->y = pos->z = 0.0f;
    rot->x = rot->y = rot->z = 0.0f;
    switch (creature->type) {
    case 31:
        pos->x = -0.86f;
        pos->y = 0.38f;
        pos->z = 0.03f;
        rot->x = 93.53f;
        rot->y = -108.76f;
        rot->z = 86.9f;
        break;
    case 46:
        pos->x = 0.0f;
        pos->y = -0.1f;
        pos->z = 0.4f;
        rot->x = 90.6f;
        rot->y = 0.2f;
        rot->z = -0.05f;
        break;
    case 28:
        if (creature->model == 92) {
            pos->x = -0.05f;
            pos->y = -0.04f;
            pos->z = -0.04f;
            rot->x = -175.5f;
            rot->y = -9.5f;
            rot->z = 269.0f;
        }
        break;
    case 48:
        pos->x = 0.37f;
        pos->y = -0.37f;
        pos->z = creature_weapon_offset_z;
        rot->x = 89.82f;
        rot->y = 49.0f;
        rot->z = 90.28f;
        break;
    }
}
