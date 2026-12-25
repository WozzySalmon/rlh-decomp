/* automap_floor_for_player 0x164358: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since batch
 * r771: MATCH with the floor table's floor_index).
 * Which automap floor the player is on, from the game state (0xd-0x42, a jump table) and the player's height y:
 * each state has its own height bands (ladders of thresholds in world units); heights in no band, and other
 * states, keep the floor in view (automap_floor_table.floor_index). The height is a float, converted for each test: the bands
 * compare against double constants, except state 0x42's first band, a single-precision test against 256 (verified
 * from the disassembly; the bands' meaning inferred). Two bands test the negation of the complement, !(y < 252.0)
 * and !(y > 255.0), which is the original's own form. */
#include "automap.h"
#include "gameplay.h"
#include "attach.h"
#include "screen.h"

int automap_floor_for_player(void)
{
    int result = automap_floor_table.floor_index;
    Actor *player = controlled_actor;
    RwV3d *position;
    float y;

    if (player->attach != 0)
        position = actor_target_position(player->attach);
    else
        position = &player->pos;
    y = position->y;

    switch (game_state) {
    case 0x2f:
        result = !(y < 252.0);
        break;
    case 0x17:
        if (y < 260.0)
            result = 0;
        else if (y > 260.0) {
            if (y < 270.0)
                result = 1;
        }
        break;
    case 0x0d: case 0x20: case 0x2d: case 0x33:
        result = !(y > 255.0);
        break;
    case 0x21: case 0x23:
        result = y > 254.5;
        break;
    case 0x25:
        if (y > 429.0) result = 0;
        else if (y > 389.0) result = 1;
        else if (y > 384.0) result = 2;
        else if (y > 368.0) result = 3;
        else if (y > 331.0) result = 4;
        else if (y > 320.0) result = 5;
        else if (y > 313.0) result = 6;
        else if (y > 300.0) result = 7;
        break;
    case 0x27:
        if (y > 429.0) result = 0;
        else if (y > 389.0) result = 1;
        else if (y > 384.0) result = 2;
        else if (y > 368.0) result = 3;
        else if (y > 331.0) result = 4;
        else if (y > 320.0) result = 5;
        else if (y > 313.0) result = 6;
        else if (y > 300.0) result = 7;
        else if (y > 269.0) result = 8;
        else if (y > 258.0) result = 9;
        else if (y > 236.0) result = 10;
        break;
    case 0x39:
        if (y < 253.0)
            result = 0;
        else
            result = y < 258.0 ? 1 : 2;
        break;
    case 0x3a:
        result = y < 254.0;
        break;
    case 0x42:
        if (y <= 256)
            result = 0;
        else
            result = y < 265.0 ? 1 : 2;
        break;
    }
    return result;
}
