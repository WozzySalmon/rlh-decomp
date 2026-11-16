/* npc_held_item_offset 0x1310d8: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since the zeros
 * are chained stores (a = b = c = 0.0f), the data block base is hoisted (d = ACTOR_DATA), and the item test is a
 * not-any-of early return before the zero/values choice).
 * Fills in the position offset and the rotation (degrees) of an item held in a character's hand, by the
 * character's type and the item's type. Returns 0 for an item type not supported (character types 12 and 13), 1
 * otherwise; for types 3 and 0x14 always 1, for the rest 1 only if the character does not already hold an item of
 * that type. */
#include "npc.h"

int npc_held_item_offset(Actor *actor, Actor *item, float *position, float *rotation)
{
    char *d = ACTOR_DATA(actor);
    Actor *weapon;
    int item_type;

    position[0] = position[1] = position[2] = 0.0f;
    rotation[0] = rotation[1] = rotation[2] = 0.0f;
    switch (actor->type) {
    case 3:
        position[0] = 0.5f; position[1] = 0.05000000074505806f; position[2] = -0.10999999940395355f;
        rotation[0] = 2.0999999046325684f; rotation[1] = -13.149999618530273f; rotation[2] = 72.55000305175781f;
        return 1;
    case 12:
    case 13:
        item_type = item->type;
        if (item_type != 0x70 && item_type != 0x102 && item_type != 0x10f && item_type != 0x117)
            return 0;
        if (item_type == 0x117) {
            position[0] = 0.0f; position[1] = 0.0f; position[2] = 0.0f;
            rotation[0] = 0.0f; rotation[1] = 0.0f; rotation[2] = 0.0f;
        } else {
            position[0] = 0.5f; position[1] = 0.009999999776482582f; position[2] = 0.07999999821186066f;
            rotation[0] = 7.079999923706055f; rotation[1] = 84.30000305175781f; rotation[2] = 94.91000366210938f;
        }
        break;
    case 0x14:
        return 1;
    case 7:
        if (item->type == 300) {
            position[0] = 0.14000000059604645f; position[1] = 0.0f; position[2] = -0.029999999329447746f;
            rotation[0] = 28.5f; rotation[1] = 82.2699966430664f; rotation[2] = 63.5f;
        } else {
            position[0] = 0.47999998927116394f; position[1] = -0.019999999552965164f; position[2] = 0.019999999552965164f;
            rotation[0] = 41.0f; rotation[1] = 81.2699966430664f; rotation[2] = 63.5f;
        }
        break;
    default:
        break;
    }
    weapon = *(Actor **)(d + 116);
    return weapon == 0 || weapon->type != item->type;
}
