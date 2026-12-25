/* menu_object_reset 0x175c70: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Resets a menu object's
 * selection (index -1 at +0x2c) and clears four other words, then returns the object (verified from the disassembly;
 * field roles open). */
#include "ingame_menu.h"

typedef struct MenuObject {
    unsigned int presses[10];    /* +0x00 as CheatInput */
    char unknown_28[0x04];       /* +0x28 nothing uses it by name; its meaning is open */
    int index;                   /* +0x2c the selection, -1 none (verified: stored -1) */
    int state;                   /* +0x30 CheatInput.state: 0 idle (verified: cheat_register, cheat_input) */
    int count;                   /* +0x34 CheatInput.count, presses recorded (verified) */
    int armed;                   /* +0x38 CheatInput.armed (verified) */
    CheatEntry *entries[10];     /* +0x3c CheatInput's cheats (verified: cheat_register) */
    int entry_count;             /* +0x64 the number of cheats registered, CHEAT_ENTRY_COUNT (verified: cheat_register) */
} MenuObject;

void *menu_object_reset(void *object)
{
    MenuObject *o = object;

    o->index = -1;
    o->state = 0;
    o->count = 0;
    o->armed = 0;
    o->entry_count = 0;
    return o;
}
