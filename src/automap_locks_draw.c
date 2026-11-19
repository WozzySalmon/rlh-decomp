/* automap_locks_draw 0x166e58: byte for byte the original's (match_check.py: MATCH, 2026-11-18). What it took:
 * - the automap globals as fields of automap_floor_table (automap.h): the original reaches scale, pan and the
 *   floor in view from one base register holding 0x2e03c0;
 * - the turn into map space as automap_to_map (automap.h), an inline function taking the position by pointer
 *   (inferred: automap_label_draw runs the same words and matches with it too; screen22_draw has the same steps);
 * - in automap_to_map, the turn matrix's identity written as RenderWare's RwMatrixSetIdentity macro (chained
 *   stores in a do-while), which is its store order, and x and z held in locals around the first adjustment, which
 *   is the original's order of stores and negation.
 * Draws the lock marker model (model group 364) at each position in the list: the position is shifted by 256 on x
 * and z, z negated, moved by the floor object's frame, turned half a turn about x and then about y, and put on the
 * screen by the automap's scale and pan (verified: disassembly). */
#include "automap.h"
#include "ui_draw.h"

void automap_locks_draw(AutomapList *list)
{
    RwMatrix place;
    AutomapNode *node;
    RwV3d *saved;
    RwV3d position;

    if (list == 0)
        return;
    matrix_identity(&place);
    place.right.x = place.up.y = place.at.z = 0.11f;
    for (node = list->head; node != 0; node = node->next) {
        saved = node->data;
        position.x = saved->x;
        position.y = saved->y;
        position.z = saved->z;
        automap_to_map(&position);
        place.pos.x = automap_floor_table.pan_x * automap_floor_table.scale - position.x * automap_floor_table.scale;
        place.pos.y = automap_floor_table.pan_y * automap_floor_table.scale - position.z * automap_floor_table.scale;
        place.pos.z = -0.1f;
        ui_model_render(&place, MODEL_CLUMP(364), 1);
    }
}
