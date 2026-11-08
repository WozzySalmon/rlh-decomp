/* screen14_draw 0x178ef0: draws the pickup receipt screen: the receipt
 * model (group 322), while the receipt is active the heading and one
 * "<count> x <name>" line for each item, then the "continue" prompt
 * (verified from the disassembly; strings are STRINGS.RES offsets
 * 0x6960 and 0x6c2e, inferred from their use). */
#include "ui_draw.h"
#include "hud.h"
#include "receipt.h"
#include "container.h"
#include "strings.h"
#include "system.h"

void screen14_draw(void)
{
    unsigned char colour[4];
    char line[64];
    unsigned int i;

    ui_camera_begin(0, 0, 0, 1, 1);
    ui_model_render(receipt_state.model, model_groups[322].clump, 0);
    if (receipt_state.active) {
        text_colour(colour, 0);
        font_current = 0;
        text_set_colour(colour);
        text_set_clip(140, 300, 160, 485);
        text_layout(strings_res + 0x6960, 1, 0, 1, 1.0f, 0);
        text_set_clip(160, 300, 320, 675);
        if (receipt_state.count) {
            for (i = 0; i < (unsigned int)receipt_state.count; i++) {
                ContainerItem *item = &((ContainerItem *)receipt_state.items)[i];

                if (item->type && item->count) {
                    sprintf(line, "%d x %s", item->count, string_lookup(item_names, item->type));
                    text_layout(line, 0, 0, 1, 1.0f, 0);
                }
            }
        }
    }
    text_set_clip(335, 300, 355, 675);
    text_layout(strings_res + 0x6c2e, 1, 4, 1, 1.0f, 0);
    hud_end();
}
