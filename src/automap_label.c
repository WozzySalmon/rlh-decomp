/* automap_label 0x165250: when the automap is loaded, adds a label (name from the label table, position, id) to the floor's label list, and its legend entry (name, text, kind, id) if the legend has none of that name. */
#include "automap.h"

void automap_label(int id, int kind, RwV3d *position)
{
    char *name;
    AutomapLabel *label;
    AutomapLegend *legend;

    if (!automap_loaded)
        return;
    automap_floor_sync();
    name = string_lookup(automap_label_names, id);
    mem_layer_push(3, 0);
    label = mem_alloc_tracked(0x30);
    label->position.x = position->x;
    label->position.y = position->y;
    label->position.z = position->z;
    *(char **)label = name;
    label->index = id;
    list_add(automap_floor->section->labels, 0, label);
    if (list_find(automap_floor->section->legend, name) == 0) {
        char *text;

        legend = mem_alloc_tracked(16);
        *(char **)legend = name;
        text = string_lookup(automap_legend_names, kind);
        legend->index_a = kind;
        legend->index_b = id;
        *(char **)((char *)legend + 4) = text;
        list_add(automap_floor->section->legend, 0, legend);
    }
    mem_layer_pop(3);
}
