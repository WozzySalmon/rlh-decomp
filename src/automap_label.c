/* automap_label 0x165250: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the floor pointer
 * is the floor table's own member (automap_floor_table.floor, one base for the whole function), automap_loaded is
 * this file's gp-relative data (OWN), and the label's position is written through a pointer to it (RwV3d *pos =
 * &label->position), so its address is formed once).
 * When the automap is loaded, adds a label (name from the label table, position, id) to the floor's label list,
 * and its legend entry (name, text, kind, id) if the legend has none of that name. */
#include "automap.h"

OWN(0x40fbb0, int automap_loaded);   /* automap.h names it */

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
    {
        RwV3d *pos = &label->position;

        pos->x = position->x;
        pos->y = position->y;
        pos->z = position->z;
    }
    label->name = name;
    label->index = id;
    list_add(automap_floor_table.floor->section->labels, 0, label);
    if (list_find(automap_floor_table.floor->section->legend, name) == 0) {
        char *text;

        legend = mem_alloc_tracked(16);
        legend->name = name;
        text = string_lookup(automap_legend_names, kind);
        legend->index_a = kind;
        legend->index_b = id;
        legend->text = text;
        list_add(automap_floor_table.floor->section->legend, 0, legend);
    }
    mem_layer_pop(3);
}
