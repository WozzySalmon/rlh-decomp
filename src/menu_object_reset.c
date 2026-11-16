/* menu_object_reset 0x175c70: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Resets a menu object's
 * selection (index -1 at +0x2c) and clears four other words, then returns the object (verified from the disassembly;
 * field roles open). */
#include "ingame_menu.h"

typedef struct MenuObject {
    char unknown_00[0x2c];
    int index;                   /* +0x2c the selection, -1 none (verified: stored -1) */
    int field_30;                /* +0x30 cleared (verified; role open) */
    int field_34;                /* +0x34 cleared (verified; role open) */
    int field_38;                /* +0x38 cleared (verified; role open) */
    char unknown_3c[0x28];
    int field_64;                /* +0x64 cleared (verified; role open) */
} MenuObject;

void *menu_object_reset(void *object)
{
    MenuObject *o = object;

    o->index = -1;
    o->field_30 = 0;
    o->field_34 = 0;
    o->field_38 = 0;
    o->field_64 = 0;
    return o;
}
