/* automap_labels_draw 0x1674b8: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the
 * position copy is written field by field through a pointer to the label's position, which copies it in three
 * float moves (lwc1/swc1) with the member address in v1, not as an integer block copy).
 * Draws each label in the list (its name at its saved position, on a copy of the position) with
 * automap_label_draw. */
#include "automap.h"

void automap_labels_draw(AutomapList *list)
{
    AutomapNode *node;

    if (list == 0)
        return;
    for (node = list->head; node != 0; node = node->next) {
        AutomapLabel *label = node->data;
        RwV3d *src = &label->position;
        RwV3d position;

        position.x = src->x;
        position.y = src->y;
        position.z = src->z;
        automap_label_draw(label->name, &position);
    }
}
