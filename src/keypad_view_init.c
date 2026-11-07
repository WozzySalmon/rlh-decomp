/* keypad_view_init 0x17a930: sets the keypad model's matrix: scale 1, z -0.44 (verified). */
#include "keypad.h"

void keypad_view_init(void)
{
    keypad.matrix.at.z = 1.0f;
    keypad.matrix.pos.z = -0.44f;
    keypad.matrix.right.x = 1.0f;
    keypad.matrix.up.y = 1.0f;
}
