/* gamestate49_cb0 0x1003a8: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Enter of game state 0x49 (the splash slides): loads the "title" bitmap into
 * slot 5, makes slide 5 the current one, sets sprite slot 5 to the 512x448 screen with the full texture and
 * zeroes the frame counter (verified: disassembly; roles inferred). */
#include "intro.h"

void gamestate49_cb0(void)
{
    bitmap_slot_load_default(splash_bitmap_name, 0, 5);
    splash_slide = 5;
    screen_sprite_set(5, 0, 0, 512, 448, 0.0f, 0.0f, 1.0f, 1.0f);
    state_frame_counter = 0;
}
