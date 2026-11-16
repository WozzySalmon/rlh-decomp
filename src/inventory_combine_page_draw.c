/* inventory_combine_page_draw 0x176840: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since the
 * two combine flags are the file's own gp-relative data (OWN), and the tall-part scale is one local set to 0.025
 * then 0.05 and stored once, which gives the original's branch-likely).
 * Draws the combine page after its
 * models: the item list rows, the draw message 0x24 to each part chosen
 * (stacked down the page, bigger when the part is tall), and the refusal
 * or failure text (verified from the disassembly; roles from the port's
 * combine-rules.md). */
#include "ui_draw.h"
#include "actor_kind.h"
#include "inventory_menu.h"
#include "strings.h"

OWN(0x40ff2c, int combine_limit_reached);
OWN(0x40ff30, int combine_merge_failed);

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
        if (inventory_menu.part_kind[i] == KIND_WEAPON)
            part = (Actor *)inventory_weapon_by_order(inventory_menu.part_index[i]);
        else
            part = (Actor *)inventory_item_at(inventory_menu.part_index[i]);
        if (part) {
            float ratio = part->box_size_z / part->height;
            float s = 0.025f;

            if (2.0f < ratio)
                s = 0.05f;
            data[4] = s;
            actor_send_message(part, 0, MSG_SHOW, (int)data, 0);
        }
    }
    if (combine_limit_reached) {
        text_set_clip(190, 460, 350, 600);
        text_from_fb_x(460, 190);
        text_layout(strings_res + 0x6a5b, 0, 0, 1, 0, 1.0f);
    } else if (combine_merge_failed) {
        text_set_clip(190, 460, 350, 600);
        text_from_fb_x(460, 190);
        text_layout(strings_res + 0x6a4d, 0, 0, 1, 0, 1.0f);
    }
}
