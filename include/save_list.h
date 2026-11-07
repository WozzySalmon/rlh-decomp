/* save_list.h: the save/load list screens' cursor (screen 2, the options list). */
#ifndef SAVE_LIST_H
#define SAVE_LIST_H
#include "rlh.h"
#include "screen.h"

/* The list cursor: row (a signed byte, 0-6) at 0x2ef964 and its top row at 0x2ef966, inside menu_load_state (0x2ef960; verified: screen02_input). */
#define SAVE_LIST_ROW (*(signed char *)&menu_load_state[4])
#define SAVE_LIST_TOP (*(signed char *)&menu_load_state[6])

/* The slider tick colour, 4 colour bytes at 0x40fd00 (named by the export; verified use). */
extern unsigned char slider_tick_colour_dim[4] AT(0x40fd00);
/* 0x173198: eases a colour record `in` toward a target into `out` (args verified from the calls, roles open). */
void hud_lerp_colour(float amount, unsigned char *out, unsigned char *in, int id, int a3, int a4, int a5);
#endif
