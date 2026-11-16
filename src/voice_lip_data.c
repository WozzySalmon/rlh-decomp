/* voice_lip_data 0x1eb518: looks a voice line up in the level's lip table; when found fills *out (levels, step 0,
 * length or 99999, the handle), pauses the voice (sound_lip_data) and returns 1; else clears out->levels and
 * returns 0. */
#include "anim_frames.h"
#include "sound.h"

int voice_lip_data(int line, int handle, LipSync *out)
{
    int i;

    if (lip_records == 0 || lip_record_count <= 0) {
        out->levels = 0;
        return 0;
    }
    for (i = 0; i < lip_record_count; i++) {
        LipRecord *r = &lip_records[i];

        if (r->line == line) {
            out->levels = r->levels;
            out->length = r->length;
            if (r->length == 0)
                out->length = 99999;
            out->handle = handle;
            out->step = 0;
            sound_lip_data(handle);
            return 1;
        }
    }
    out->levels = 0;
    return 0;
}
