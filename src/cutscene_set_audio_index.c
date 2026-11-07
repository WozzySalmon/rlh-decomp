/* cutscene_set_audio_index 0x161860: logs and stores the current cutscene audio index. */
#include "cutscene.h"
#include "system.h"

void cutscene_set_audio_index(int index)
{
    debug_printf("###CUTSCENE AUDIO INDEX = %d###\n", index);
    cutscene_audio_index = index;
}
