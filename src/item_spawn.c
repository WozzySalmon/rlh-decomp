/* item_spawn 0x1b3fd8: creates an item of this type (actor kind by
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
    RwV3d *pos = &controlled_actor->pos;
    RwMatrix *matrix = (RwMatrix *)&controlled_actor->right;

    if (controlled_actor->attach)
        pos = actor_target_position(controlled_actor->attach);
    if (controlled_actor->attach)
        matrix = (RwMatrix *)path_point_position(controlled_actor->attach);
    return actor_create(kind, type, pos, matrix, item_template_find(type), 0, 0);
}
