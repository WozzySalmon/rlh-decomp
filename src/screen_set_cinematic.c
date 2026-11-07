/* screen_set_cinematic 0x172e68: stores the cinematic flag (nothing reads it; frontend-rules.md). */
#include "screen.h"

void screen_set_cinematic(int flag)
{
    screen_cinematic = flag;
}
