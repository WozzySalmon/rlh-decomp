/* fade_level 0x16ec30: The screen tint's seventh word (+0x10 of the record at 0x41e030), which frontend_draw tests to
 * draw the held tint (verified). */
#include "screen.h"

int fade_level(void)
{
    return screen_tint.seventh;
}
