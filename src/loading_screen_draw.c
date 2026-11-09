/* loading_screen_draw 0x1b6660: UNCHECKED (match_check.py: NO MATCH, 3 words differ, ours 79 words, original 79; in the second screen_rect_draw call the original sets the two float arguments (mov.s f13, f15) before the t1 clear and ours the t1 clear first with mov.s f15 in the delay slot). Draws the loading picture (inferred): unless the level being loaded is 0x4a, picks the picture
 * (loading_image), loads it into bitmap slot 5 if the slot is empty, draws it over the whole 512 x 448 screen into both display buffers
 * (view_start_frame 1 then 0), and frees the slot. Verified from the disassembly. */
#include "level_data.h"
#include "bitmap.h"
#include "ui_draw.h"
#include "renderware.h"

OWN(0x41048c, unsigned int level_requested);   /* the level number being loaded (path.h's) */

void loading_screen_draw(void)
{
    if (level_requested == 74)
        return;
    loading_image();
    if (bitmap_slots[5] == 0)
        bitmap_slot_load((char *)loading_image_name, 0, 0, 0, 5, 1);
    view_start_frame(1);
    RwRenderStateSet(10, 2);
    RwRenderStateSet(11, 1);
    screen_rect_draw(5, 0, 0, 512, 448, 0, 0.0f, 0.0f, 1.0f, 1.0f);
    brightness_apply(0, 1);
    view_start_frame(0);
    RwRenderStateSet(10, 2);
    RwRenderStateSet(11, 1);
    screen_rect_draw(5, 0, 0, 512, 448, 0, 0.0f, 0.0f, 1.0f, 1.0f);
    brightness_apply(0, 1);
    bitmap_slot_free(5, 1);
}
