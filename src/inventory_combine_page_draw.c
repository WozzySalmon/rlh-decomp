/* inventory_combine_page_draw 0x176840: draws the combine page after its
 * models: the item list rows, the draw message 0x24 to each part chosen
 * (stacked down the page, bigger when the part is tall), and the refusal
 * or failure text (verified from the disassembly; roles from the port's
 * combine-rules.md). */
#include "ui_draw.h"
#include "inventory_menu.h"
#include "strings.h"

void inventory_combine_page_draw(void)
{
    int rows[7] = { -1, -1, -1, -1, -1, -1, -1 };
    float data[6];   /* the message's x, y, z, (unset), scale, 0 */
    int i;

    inventory_list_rows(rows);
    inv_items_draw();
    for (i = 0; i < inventory_menu.part_count; i++) {
        Actor *part;

        data[0] = 0.028f;
        data[1] = 0.012f - (float)i * 0.03f;
        data[2] = -0.3f;
        data[5] = 0.0f;
        if (inventory_menu.part_kind[i] == 12)
            part = (Actor *)inventory_weapon_by_order(inventory_menu.part_index[i]);
        else
            part = (Actor *)inventory_item_at(inventory_menu.part_index[i]);
        if (part) {
            float ratio = part->box_size_z / part->height;

            if (!(2.0f < ratio))
                data[4] = 0.025f;
            else
                data[4] = 0.05f;
            actor_send_message(part, 0, 0x24, (int)data, 0);
        }
    }
    if (combine_limit_reached) {
        text_set_clip(190, 460, 350, 600);
        text_from_fb_x(460, 190);
        text_layout(strings_res + 0x6a5b, 0, 0, 1, 1.0f, 0);
    } else if (combine_merge_failed) {
        text_set_clip(190, 460, 350, 600);
        text_from_fb_x(460, 190);
        text_layout(strings_res + 0x6a4d, 0, 0, 1, 1.0f, 0);
    }
}
