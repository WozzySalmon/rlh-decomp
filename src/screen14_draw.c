/* screen14_draw 0x178ef0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the line buffer
 * is 256 bytes (the original's 368-byte frame), the clump comes from model_records (the record base, MODEL_CLUMP),
 * the item address is the index added to the base, and the count guard is the for loop's own test (no enclosing
 * if)).
 * Draws the pickup receipt screen: the receipt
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
    char line[256];
    unsigned int i;

    ui_camera_begin(0, 0, 0, 1, 1);
    ui_model_render(receipt_state.model, MODEL_CLUMP(322), 0);
    if (receipt_state.active) {
        text_colour(colour, 0);
        font_current = 0;
        text_set_colour(colour);
        text_set_clip(140, 300, 160, 485);
        text_layout(strings_res + 0x6960, 1, 0, 1, 0, 1.0f);
        text_set_clip(160, 300, 320, 675);
        for (i = 0; i < (unsigned int)receipt_state.count; i++) {
            /* the index added to the base, not the reverse: the original's
             * address arithmetic (verified from the addu's registers) */
            ContainerItem *item = (ContainerItem *)(i * sizeof(ContainerItem) + (int)receipt_state.items);

            if (item->type && item->count) {
                sprintf(line, "%d x %s", item->count, string_lookup(item_names, item->type));
                text_layout(line, 0, 0, 1, 0, 1.0f);
            }
        }
    }
    text_set_clip(335, 300, 355, 675);
    text_layout(strings_res + 0x6c2e, 1, 4, 1, 0, 1.0f);
    hud_end();
}
