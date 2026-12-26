/* music_cues_clear 0x1d9138: Clears the mode of the three music cues, last first (verified from the words). */
#include "music.h"

void music_cues_clear(void)
{
    int i;

    for (i = 2; i >= 0; i--)
        music_cues[i].mode = 0;
}
