/* automap_legend_draw 0x1670a8: writes the legend down the right side of the automap, one line per entry (its name followed by its text, font 0, scale 0.8), 18 pixels apart from y 78. */
#include "automap.h"
#include "system.h"
#include "text.h"

void automap_legend_draw(AutomapList *list)
{
    AutomapNode *node;
    int y = 0x4e0000;

    if (list == 0)
        return;
    for (node = list->head; node != 0; node = node->next) {
        AutomapLegend *entry = node->data;
        char line[0x30];

        font_current = 0;
        text_set_clip(10, 10, 438, 630);
        text_from_fb_x(425, y >> 16);
        y += 0x120000;
        strcpy(line, entry->name);
        strcat(line, entry->text);
        text_layout(line, 0, 0, 0, 0.8f, 0);
    }
}
