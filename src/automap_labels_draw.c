/* automap_labels_draw 0x1674b8: draws each label in the list (its name at its saved position, on a copy of the position) with automap_label_draw. */
#include "automap.h"

void automap_labels_draw(AutomapList *list)
{
    AutomapNode *node;

    if (list == 0)
        return;
    for (node = list->head; node != 0; node = node->next) {
        AutomapLabel *label = node->data;
        RwV3d position;

        position = label->position;
        automap_label_draw(label->name, &position);
    }
}
