/* loading_screen_draw 0x1b6660: byte for byte the original's (match_check.py: MATCH, 2026-11-12 ).
 * Draws the loading picture (inferred): unless the level being loaded is 0x4a, picks the picture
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
    RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDONE);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDZERO);
    screen_rect_draw(5, 0, 0, 512, 448, 0.0f, 0.0f, 1.0f, 1.0f, 0);
    brightness_apply(0, 1);
    view_start_frame(0);
    RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDONE);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDZERO);
    screen_rect_draw(5, 0, 0, 512, 448, 0.0f, 0.0f, 1.0f, 1.0f, 0);
    brightness_apply(0, 1);
    bitmap_slot_free(5, 1);
}
