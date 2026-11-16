/* item_spawn 0x1b3fd8: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the two ifs as ?:
 * expressions: each default pointer then fills its branch's delay slot (and pos/matrix get s2/s1)).
 * Creates an item of this type (actor kind by
 * item_class_for_type, its template) at the controlled actor's attachment
 * point, or at its own position and matrix (+0x90, +0x60) when it has none.
 * Arguments of actor_create after the template are 0 (verified). */
#include "inventory.h"
#include "gameplay.h"
#include "attach.h"
#include "scriptent.h"
#include "item.h"

Actor *item_spawn(int type)
{
    int kind = item_class_for_type(type);
    RwV3d *pos = controlled_actor->attach
                     ? actor_target_position(controlled_actor->attach)
                     : &controlled_actor->pos;
    RwMatrix *matrix = controlled_actor->attach
                           ? (RwMatrix *)path_point_position(controlled_actor->attach)
                           : (RwMatrix *)&controlled_actor->right;

    return actor_create(kind, type, pos, matrix, item_template_find(type), 0, 0);
}
